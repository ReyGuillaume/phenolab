#include <gtest/gtest.h>
#include "renderer/RayCaster.h"
#include "ui/Viewport3D.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

using namespace phenolab;

// Test fixture for ray casting tests
class RayCasterTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize GLFW and OpenGL context for tests requiring it
        if (!glfwInit()) {
            FAIL() << "Failed to initialize GLFW";
        }
        
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        
        window = glfwCreateWindow(800, 600, "Test Window", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            FAIL() << "Failed to create GLFW window";
        }
        
        glfwMakeContextCurrent(window);
    }
    
    void TearDown() override {
        if (window) {
            glfwDestroyWindow(window);
        }
        glfwTerminate();
    }
    
    GLFWwindow* window = nullptr;
};

// Test 1: Ray creation from screen coordinates (center of screen)
TEST_F(RayCasterTest, RayFromScreenCenter) {
    int width = 800;
    int height = 600;
    
    // Simple camera matrices
    glm::mat4 view = glm::lookAt(
        glm::vec3(0.0f, 0.0f, 5.0f),  // Camera position
        glm::vec3(0.0f, 0.0f, 0.0f),  // Look at origin
        glm::vec3(0.0f, 1.0f, 0.0f)   // Up vector
    );
    
    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        static_cast<float>(width) / height,
        0.1f,
        100.0f
    );
    
    // Ray from center of screen
    float centerX = width / 2.0f;
    float centerY = height / 2.0f;
    
    Ray ray = RayCaster::createRayFromScreen(
        centerX, centerY,
        width, height,
        view, projection
    );
    
    // Ray from screen center should point roughly towards -Z (into screen)
    // with slight variation due to perspective
    EXPECT_NEAR(ray.direction.x, 0.0f, 0.01f);
    EXPECT_NEAR(ray.direction.y, 0.0f, 0.01f);
    EXPECT_LT(ray.direction.z, 0.0f);  // Should point into screen (-Z)
    
    // Direction should be normalized
    float length = glm::length(ray.direction);
    EXPECT_NEAR(length, 1.0f, 1e-5f);
}

// Test 2: Ray creation from screen corners
TEST_F(RayCasterTest, RayFromScreenCorners) {
    int width = 800;
    int height = 600;
    
    glm::mat4 view = glm::lookAt(
        glm::vec3(0.0f, 0.0f, 5.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    
    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        static_cast<float>(width) / height,
        0.1f,
        100.0f
    );
    
    // Top-left corner
    Ray rayTL = RayCaster::createRayFromScreen(0, 0, width, height, view, projection);
    EXPECT_LT(rayTL.direction.x, 0.0f);  // Should point left
    EXPECT_GT(rayTL.direction.y, 0.0f);  // Should point up
    
    // Bottom-right corner
    Ray rayBR = RayCaster::createRayFromScreen(width, height, width, height, view, projection);
    EXPECT_GT(rayBR.direction.x, 0.0f);  // Should point right
    EXPECT_LT(rayBR.direction.y, 0.0f);  // Should point down
    
    // All rays should be normalized
    EXPECT_NEAR(glm::length(rayTL.direction), 1.0f, 1e-5f);
    EXPECT_NEAR(glm::length(rayBR.direction), 1.0f, 1e-5f);
}

// Test 3: Ray-triangle intersection (basic hit)
TEST_F(RayCasterTest, RayTriangleIntersectionHit) {
    // Ray pointing down -Z axis
    Ray ray;
    ray.origin = glm::vec3(0.0f, 0.0f, 5.0f);
    ray.direction = glm::vec3(0.0f, 0.0f, -1.0f);
    
    // Triangle in XY plane at Z=0
    glm::vec3 v0(-1.0f, -1.0f, 0.0f);
    glm::vec3 v1( 1.0f, -1.0f, 0.0f);
    glm::vec3 v2( 0.0f,  1.0f, 0.0f);
    
    float t, u, v;
    bool hit = RayCaster::intersectTriangle(ray, v0, v1, v2, t, u, v);
    
    EXPECT_TRUE(hit);
    EXPECT_NEAR(t, 5.0f, 1e-4f);  // Distance to plane at Z=0
    
    // Barycentric coordinates should be valid (u >= 0, v >= 0, u+v <= 1)
    EXPECT_GE(u, 0.0f);
    EXPECT_GE(v, 0.0f);
    EXPECT_LE(u + v, 1.0f);
}

// Test 4: Ray-triangle intersection (miss)
TEST_F(RayCasterTest, RayTriangleIntersectionMiss) {
    // Ray pointing away from triangle
    Ray ray;
    ray.origin = glm::vec3(0.0f, 0.0f, 5.0f);
    ray.direction = glm::vec3(0.0f, 0.0f, 1.0f);  // Wrong direction
    
    glm::vec3 v0(-1.0f, -1.0f, 0.0f);
    glm::vec3 v1( 1.0f, -1.0f, 0.0f);
    glm::vec3 v2( 0.0f,  1.0f, 0.0f);
    
    float t, u, v;
    bool hit = RayCaster::intersectTriangle(ray, v0, v1, v2, t, u, v);
    
    EXPECT_FALSE(hit);
}

// Test 5: Ray-triangle intersection (off to the side)
TEST_F(RayCasterTest, RayTriangleIntersectionOffside) {
    // Ray pointing down -Z but offset to the side
    Ray ray;
    ray.origin = glm::vec3(5.0f, 0.0f, 5.0f);  // Far to the right
    ray.direction = glm::vec3(0.0f, 0.0f, -1.0f);
    
    // Small triangle at origin
    glm::vec3 v0(-0.5f, -0.5f, 0.0f);
    glm::vec3 v1( 0.5f, -0.5f, 0.0f);
    glm::vec3 v2( 0.0f,  0.5f, 0.0f);
    
    float t, u, v;
    bool hit = RayCaster::intersectTriangle(ray, v0, v1, v2, t, u, v);
    
    EXPECT_FALSE(hit);  // Ray misses triangle
}

// Test 6: Ray-mesh intersection (cube)
TEST_F(RayCasterTest, RayMeshIntersectionCube) {
    // Create a simple cube mesh
    std::vector<glm::vec3> vertices = {
        // Front face
        glm::vec3(-0.5f, -0.5f,  0.5f),  // 0
        glm::vec3( 0.5f, -0.5f,  0.5f),  // 1
        glm::vec3( 0.5f,  0.5f,  0.5f),  // 2
        glm::vec3(-0.5f,  0.5f,  0.5f),  // 3
        // Back face
        glm::vec3(-0.5f, -0.5f, -0.5f),  // 4
        glm::vec3(-0.5f,  0.5f, -0.5f),  // 5
        glm::vec3( 0.5f,  0.5f, -0.5f),  // 6
        glm::vec3( 0.5f, -0.5f, -0.5f)   // 7
    };
    
    std::vector<uint32_t> indices = {
        0, 1, 2,  2, 3, 0,  // Front
        4, 5, 6,  6, 7, 4,  // Back
        4, 0, 3,  3, 5, 4,  // Left
        1, 7, 6,  6, 2, 1,  // Right
        3, 2, 6,  6, 5, 3,  // Top
        4, 7, 1,  1, 0, 4   // Bottom
    };
    
    std::vector<glm::vec3> normals(vertices.size(), glm::vec3(0.0f, 0.0f, 1.0f));
    
    // Ray from (0, 0, 5) pointing towards origin
    Ray ray;
    ray.origin = glm::vec3(0.0f, 0.0f, 5.0f);
    ray.direction = glm::vec3(0.0f, 0.0f, -1.0f);
    
    RayHit hit = RayCaster::intersectMesh(ray, vertices, indices, normals);
    
    EXPECT_TRUE(hit.isValid());
    EXPECT_NEAR(hit.distance, 4.5f, 1e-3f);  // Hit front face at Z=0.5
    EXPECT_NEAR(hit.hitPoint.z, 0.5f, 1e-3f);
}

// Test 7: Ray-mesh intersection (no hit)
TEST_F(RayCasterTest, RayMeshIntersectionMiss) {
    // Simple triangle mesh
    std::vector<glm::vec3> vertices = {
        glm::vec3(-1.0f, -1.0f, 0.0f),
        glm::vec3( 1.0f, -1.0f, 0.0f),
        glm::vec3( 0.0f,  1.0f, 0.0f)
    };
    
    std::vector<uint32_t> indices = {0, 1, 2};
    std::vector<glm::vec3> normals(vertices.size(), glm::vec3(0.0f, 0.0f, 1.0f));
    
    // Ray pointing away from mesh
    Ray ray;
    ray.origin = glm::vec3(0.0f, 0.0f, 5.0f);
    ray.direction = glm::vec3(0.0f, 0.0f, 1.0f);  // Away from triangle
    
    RayHit hit = RayCaster::intersectMesh(ray, vertices, indices, normals);
    
    EXPECT_FALSE(hit.isValid());
}

// Test 8: Viewport picking integration
TEST_F(RayCasterTest, ViewportPickingIntegration) {
    PhenoLab::Viewport3D viewport;
    
    // Initial state: nothing hovered or selected
    EXPECT_FALSE(viewport.isObjectHovered());
    EXPECT_FALSE(viewport.isObjectSelected());
    
    // Perform picking at center of viewport
    RayHit hit = viewport.performPicking(400, 300);
    
    // Should hit the test cube (assuming it's at default position)
    EXPECT_TRUE(hit.isValid());
}

// Test 9: Selection state changes
TEST_F(RayCasterTest, SelectionStateChanges) {
    PhenoLab::Viewport3D viewport;
    
    // Initially not selected
    EXPECT_FALSE(viewport.isObjectSelected());
    
    // Deselect (should remain false)
    viewport.deselectObject();
    EXPECT_FALSE(viewport.isObjectSelected());
}

// Test 10: Multiple ray-mesh intersections (closest hit)
TEST_F(RayCasterTest, ClosestIntersection) {
    // Two triangles at different depths
    std::vector<glm::vec3> vertices = {
        // Near triangle at Z=1
        glm::vec3(-1.0f, -1.0f, 1.0f),
        glm::vec3( 1.0f, -1.0f, 1.0f),
        glm::vec3( 0.0f,  1.0f, 1.0f),
        // Far triangle at Z=-1
        glm::vec3(-1.0f, -1.0f, -1.0f),
        glm::vec3( 1.0f, -1.0f, -1.0f),
        glm::vec3( 0.0f,  1.0f, -1.0f)
    };
    
    std::vector<uint32_t> indices = {
        0, 1, 2,  // Near triangle
        3, 4, 5   // Far triangle
    };
    
    std::vector<glm::vec3> normals(vertices.size(), glm::vec3(0.0f, 0.0f, 1.0f));
    
    // Ray from Z=5 pointing down -Z
    Ray ray;
    ray.origin = glm::vec3(0.0f, 0.0f, 5.0f);
    ray.direction = glm::vec3(0.0f, 0.0f, -1.0f);
    
    RayHit hit = RayCaster::intersectMesh(ray, vertices, indices, normals);
    
    EXPECT_TRUE(hit.isValid());
    // Should hit near triangle first (at Z=1, distance=4)
    EXPECT_NEAR(hit.distance, 4.0f, 1e-3f);
    EXPECT_EQ(hit.triangleIndex, 0u);  // First triangle
}
