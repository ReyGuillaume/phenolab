#include "renderer/RayCaster.h"
#include <glm/gtc/matrix_inverse.hpp>

namespace phenolab {

Ray RayCaster::createRayFromScreen(
    float mouseX, float mouseY,
    int screenWidth, int screenHeight,
    const glm::mat4& viewMatrix,
    const glm::mat4& projectionMatrix
) {
    // Convert screen coordinates to normalized device coordinates (NDC)
    // Screen: (0,0) = top-left, (width,height) = bottom-right
    // NDC: (-1,-1) = bottom-left, (1,1) = top-right
    float x = (2.0f * mouseX) / screenWidth - 1.0f;
    float y = 1.0f - (2.0f * mouseY) / screenHeight;  // Flip Y
    
    // Create ray in NDC space (near and far plane)
    glm::vec4 rayClipNear = glm::vec4(x, y, -1.0f, 1.0f);  // Near plane
    glm::vec4 rayClipFar = glm::vec4(x, y, 1.0f, 1.0f);    // Far plane
    
    // Inverse projection to get view space
    glm::mat4 invProjection = glm::inverse(projectionMatrix);
    glm::vec4 rayViewNear = invProjection * rayClipNear;
    glm::vec4 rayViewFar = invProjection * rayClipFar;
    
    // Perspective divide
    rayViewNear /= rayViewNear.w;
    rayViewFar /= rayViewFar.w;
    
    // Inverse view to get world space
    glm::mat4 invView = glm::inverse(viewMatrix);
    glm::vec4 rayWorldNear = invView * rayViewNear;
    glm::vec4 rayWorldFar = invView * rayViewFar;
    
    // Create ray
    Ray ray;
    ray.origin = glm::vec3(rayWorldNear);
    ray.direction = glm::normalize(glm::vec3(rayWorldFar - rayWorldNear));
    
    return ray;
}

bool RayCaster::intersectTriangle(
    const Ray& ray,
    const glm::vec3& v0,
    const glm::vec3& v1,
    const glm::vec3& v2,
    float& t,
    float& u,
    float& v
) {
    // Möller-Trumbore algorithm
    glm::vec3 edge1 = v1 - v0;
    glm::vec3 edge2 = v2 - v0;
    
    glm::vec3 h = glm::cross(ray.direction, edge2);
    float a = glm::dot(edge1, h);
    
    // Ray is parallel to triangle
    if (std::abs(a) < EPSILON) {
        return false;
    }
    
    float f = 1.0f / a;
    glm::vec3 s = ray.origin - v0;
    u = f * glm::dot(s, h);
    
    // Intersection outside triangle
    if (u < 0.0f || u > 1.0f) {
        return false;
    }
    
    glm::vec3 q = glm::cross(s, edge1);
    v = f * glm::dot(ray.direction, q);
    
    // Intersection outside triangle
    if (v < 0.0f || u + v > 1.0f) {
        return false;
    }
    
    // Calculate t to find intersection point
    t = f * glm::dot(edge2, q);
    
    // Ray intersection behind origin
    if (t < EPSILON) {
        return false;
    }
    
    return true;
}

RayHit RayCaster::intersectMesh(
    const Ray& ray,
    const std::vector<glm::vec3>& vertices,
    const std::vector<uint32_t>& indices,
    const std::vector<glm::vec3>& normals
) {
    RayHit closestHit;
    closestHit.distance = std::numeric_limits<float>::max();
    
    // Test each triangle
    for (size_t i = 0; i < indices.size(); i += 3) {
        uint32_t i0 = indices[i];
        uint32_t i1 = indices[i + 1];
        uint32_t i2 = indices[i + 2];
        
        // Bounds check
        if (i0 >= vertices.size() || i1 >= vertices.size() || i2 >= vertices.size()) {
            continue;
        }
        
        const glm::vec3& v0 = vertices[i0];
        const glm::vec3& v1 = vertices[i1];
        const glm::vec3& v2 = vertices[i2];
        
        float t, u, v;
        if (intersectTriangle(ray, v0, v1, v2, t, u, v)) {
            // Check if this is closer than previous hits
            if (t < closestHit.distance) {
                closestHit.distance = t;
                closestHit.hitPoint = ray.at(t);
                closestHit.triangleIndex = static_cast<uint32_t>(i / 3);
                
                // Calculate barycentric coordinates (w = 1 - u - v)
                float w = 1.0f - u - v;
                closestHit.barycentric = glm::vec3(u, v, w);
                
                // Interpolate normal if available
                if (!normals.empty() && 
                    i0 < normals.size() && 
                    i1 < normals.size() && 
                    i2 < normals.size()) {
                    const glm::vec3& n0 = normals[i0];
                    const glm::vec3& n1 = normals[i1];
                    const glm::vec3& n2 = normals[i2];
                    closestHit.normal = glm::normalize(w * n0 + u * n1 + v * n2);
                } else {
                    // Calculate face normal
                    glm::vec3 edge1 = v1 - v0;
                    glm::vec3 edge2 = v2 - v0;
                    closestHit.normal = glm::normalize(glm::cross(edge1, edge2));
                }
            }
        }
    }
    
    return closestHit;
}

} // namespace phenolab
