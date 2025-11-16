#pragma once

#include <glm/glm.hpp>
#include <optional>
#include <vector>

namespace phenolab {

/**
 * @brief Structure representing a ray in 3D space
 */
struct Ray {
    glm::vec3 origin;
    glm::vec3 direction;  // Must be normalized
    
    /**
     * @brief Get point along ray at distance t
     */
    glm::vec3 at(float t) const {
        return origin + t * direction;
    }
};

/**
 * @brief Structure representing a ray-triangle intersection
 */
struct RayHit {
    float distance;           // Distance along ray to hit point
    glm::vec3 hitPoint;      // World space hit position
    glm::vec3 normal;        // Interpolated normal at hit point
    glm::vec3 barycentric;   // Barycentric coordinates (u, v, w)
    uint32_t triangleIndex;  // Index of hit triangle
    
    RayHit() : distance(std::numeric_limits<float>::max()), 
               triangleIndex(static_cast<uint32_t>(-1)) {}
    
    bool isValid() const { return triangleIndex != static_cast<uint32_t>(-1); }
};

/**
 * @brief RayCaster for mouse picking in 3D viewport
 * 
 * Converts 2D screen coordinates to 3D rays and tests intersection with geometry.
 */
class RayCaster {
public:
    RayCaster() = default;
    ~RayCaster() = default;
    
    // Non-copyable, movable
    RayCaster(const RayCaster&) = delete;
    RayCaster& operator=(const RayCaster&) = delete;
    RayCaster(RayCaster&&) = default;
    RayCaster& operator=(RayCaster&&) = default;
    
    /**
     * @brief Create ray from screen coordinates
     * @param mouseX Mouse X in screen space (0 = left)
     * @param mouseY Mouse Y in screen space (0 = top)
     * @param screenWidth Width of viewport in pixels
     * @param screenHeight Height of viewport in pixels
     * @param viewMatrix Camera view matrix
     * @param projectionMatrix Camera projection matrix
     * @return Ray in world space
     */
    static Ray createRayFromScreen(
        float mouseX, float mouseY,
        int screenWidth, int screenHeight,
        const glm::mat4& viewMatrix,
        const glm::mat4& projectionMatrix
    );
    
    /**
     * @brief Test ray intersection with a single triangle
     * Uses Möller-Trumbore algorithm
     * @param ray Ray to test
     * @param v0, v1, v2 Triangle vertices
     * @param[out] t Distance along ray to intersection (if hit)
     * @param[out] u, v Barycentric coordinates (if hit)
     * @return true if intersection found
     */
    static bool intersectTriangle(
        const Ray& ray,
        const glm::vec3& v0,
        const glm::vec3& v1,
        const glm::vec3& v2,
        float& t,
        float& u,
        float& v
    );
    
    /**
     * @brief Test ray intersection with mesh
     * @param ray Ray to test
     * @param vertices Mesh vertices
     * @param indices Mesh indices (triplets for triangles)
     * @param normals Vertex normals for interpolation
     * @return RayHit with closest intersection, or invalid hit if no intersection
     */
    static RayHit intersectMesh(
        const Ray& ray,
        const std::vector<glm::vec3>& vertices,
        const std::vector<uint32_t>& indices,
        const std::vector<glm::vec3>& normals
    );
    
private:
    static constexpr float EPSILON = 1e-6f;
};

} // namespace phenolab
