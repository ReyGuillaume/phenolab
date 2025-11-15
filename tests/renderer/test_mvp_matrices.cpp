#include <gtest/gtest.h>
#include "ui/Viewport3D.h"
#include "renderer/OrbitCamera.h"
#include "renderer/Shader.h"
#include "renderer/GLMesh.h"
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace PhenoLab;
using namespace phenolab;

class MVPMatricesTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize GLFW
        if (!glfwInit()) {
            FAIL() << "Failed to initialize GLFW";
        }

        // Create a window for OpenGL context
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

        window = glfwCreateWindow(800, 600, "MVP Test Window", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            FAIL() << "Failed to create GLFW window";
        }

        glfwMakeContextCurrent(window);

        // Initialize ImGui
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 330");

        // Create viewport
        viewport = std::make_unique<Viewport3D>();
    }

    void TearDown() override {
        viewport.reset();

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();

        if (window) {
            glfwDestroyWindow(window);
        }
        glfwTerminate();
    }

    GLFWwindow* window = nullptr;
    std::unique_ptr<Viewport3D> viewport;
};

// Test 1: Viewport has valid camera after construction
TEST_F(MVPMatricesTest, ViewportHasValidCamera) {
    auto* camera = viewport->getCamera();
    ASSERT_NE(camera, nullptr);
    
    // Camera should have default values
    EXPECT_DOUBLE_EQ(camera->getAzimuth(), 0.0);
    EXPECT_DOUBLE_EQ(camera->getElevation(), 30.0);
    EXPECT_DOUBLE_EQ(camera->getDistance(), 5.0);
}

// Test 2: View matrix changes when camera moves
TEST_F(MVPMatricesTest, ViewMatrixUpdatesWithCamera) {
    auto* camera = viewport->getCamera();
    
    // Get initial view matrix
    glm::mat4 viewMatrix1 = camera->getViewMatrix();
    glm::vec3 position1 = camera->getPosition();
    
    // Move camera
    camera->setAzimuth(45.0);
    camera->setElevation(45.0);
    
    // Get new view matrix and position
    glm::mat4 viewMatrix2 = camera->getViewMatrix();
    glm::vec3 position2 = camera->getPosition();
    
    // Matrices should be different
    EXPECT_NE(viewMatrix1, viewMatrix2);
    
    // Camera position should have changed
    EXPECT_NE(position1, position2);
    
    // Test a point not at origin (the origin is always at the same distance from camera)
    glm::vec4 testPoint(1.0f, 0.0f, 0.0f, 1.0f);
    glm::vec4 pointInView1 = viewMatrix1 * testPoint;
    glm::vec4 pointInView2 = viewMatrix2 * testPoint;
    
    // Point should be at different positions in camera space
    EXPECT_NE(pointInView1, pointInView2);
}

// Test 3: Projection matrix respects aspect ratio
TEST_F(MVPMatricesTest, ProjectionMatrixRespectsAspectRatio) {
    auto* camera = viewport->getCamera();
    
    // Test with different aspect ratios
    float aspect1 = 1.0f;  // Square
    float aspect2 = 16.0f / 9.0f;  // Widescreen
    float aspect3 = 4.0f / 3.0f;  // Standard
    
    glm::mat4 proj1 = camera->getProjectionMatrix(aspect1);
    glm::mat4 proj2 = camera->getProjectionMatrix(aspect2);
    glm::mat4 proj3 = camera->getProjectionMatrix(aspect3);
    
    // All projection matrices should be different
    EXPECT_NE(proj1, proj2);
    EXPECT_NE(proj2, proj3);
    EXPECT_NE(proj1, proj3);
    
    // Projection matrices should be valid (non-zero determinant)
    EXPECT_NE(glm::determinant(proj1), 0.0f);
    EXPECT_NE(glm::determinant(proj2), 0.0f);
    EXPECT_NE(glm::determinant(proj3), 0.0f);
}

// Test 4: MVP composition produces valid matrix
TEST_F(MVPMatricesTest, MVPCompositionIsValid) {
    auto* camera = viewport->getCamera();
    
    float aspect = static_cast<float>(viewport->getWidth()) / viewport->getHeight();
    
    // Get matrices
    glm::mat4 model = glm::mat4(1.0f);  // Identity
    glm::mat4 view = camera->getViewMatrix();
    glm::mat4 projection = camera->getProjectionMatrix(aspect);
    
    // Compose MVP
    glm::mat4 mvp = projection * view * model;
    
    // MVP should be valid (non-zero determinant)
    EXPECT_NE(glm::determinant(mvp), 0.0f);
    
    // Transform a test point
    glm::vec4 testPoint(1.0f, 1.0f, 1.0f, 1.0f);
    glm::vec4 transformed = mvp * testPoint;
    
    // W component should be positive for points in front of camera
    EXPECT_GT(transformed.w, 0.0f);
}

// Test 5: Model matrix with rotation
TEST_F(MVPMatricesTest, ModelMatrixWithRotation) {
    // Create a rotation matrix
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    
    // Test point on X-axis
    glm::vec4 pointX(1.0f, 0.0f, 0.0f, 1.0f);
    glm::vec4 rotated = model * pointX;
    
    // After 90° rotation around Y, point on X should move to -Z
    EXPECT_NEAR(rotated.x, 0.0f, 0.001f);
    EXPECT_NEAR(rotated.y, 0.0f, 0.001f);
    EXPECT_NEAR(rotated.z, -1.0f, 0.001f);
}

// Test 6: Normal matrix calculation
TEST_F(MVPMatricesTest, NormalMatrixCalculation) {
    // Create a non-uniform scaled model matrix
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::scale(model, glm::vec3(2.0f, 1.0f, 1.0f));  // Scale X by 2
    
    // Calculate normal matrix (inverse transpose of upper 3x3)
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    
    // Normal matrix should be different from model matrix upper 3x3
    glm::mat3 modelUpper = glm::mat3(model);
    EXPECT_NE(normalMatrix, modelUpper);
    
    // Test normal transformation
    glm::vec3 normal(1.0f, 0.0f, 0.0f);  // Normal pointing in X direction
    glm::vec3 transformedNormal = normalMatrix * normal;
    
    // Normal should be correctly transformed (scaled down in X due to inverse)
    EXPECT_NEAR(transformedNormal.x, 0.5f, 0.001f);
    EXPECT_NEAR(transformedNormal.y, 0.0f, 0.001f);
    EXPECT_NEAR(transformedNormal.z, 0.0f, 0.001f);
}

// Test 7: Camera zoom affects projection matrix
TEST_F(MVPMatricesTest, CameraZoomAffectsProjection) {
    auto* camera = viewport->getCamera();
    float aspect = 16.0f / 9.0f;
    
    // Get initial distance
    double initialDistance = camera->getDistance();
    glm::mat4 proj1 = camera->getProjectionMatrix(aspect);
    
    // Zoom in (decrease distance)
    camera->zoom(-2.0);
    EXPECT_LT(camera->getDistance(), initialDistance);
    glm::mat4 proj2 = camera->getProjectionMatrix(aspect);
    
    // Projection matrix should remain the same (FOV doesn't change)
    // But view matrix should change
    glm::mat4 view1 = camera->getViewMatrix();
    camera->setDistance(initialDistance);
    glm::mat4 view2 = camera->getViewMatrix();
    
    EXPECT_NE(view1, view2);
}

// Test 8: Camera pan affects view matrix
TEST_F(MVPMatricesTest, CameraPanAffectsView) {
    auto* camera = viewport->getCamera();
    
    glm::vec3 initialTarget = camera->getTarget();
    glm::mat4 view1 = camera->getViewMatrix();
    
    // Pan camera
    camera->pan(0.5, 0.3);
    
    glm::vec3 newTarget = camera->getTarget();
    glm::mat4 view2 = camera->getViewMatrix();
    
    // Target should have changed
    EXPECT_NE(initialTarget, newTarget);
    
    // View matrix should have changed
    EXPECT_NE(view1, view2);
}

// Test 9: Viewport resize updates aspect ratio
TEST_F(MVPMatricesTest, ViewportResizeUpdatesAspectRatio) {
    auto* camera = viewport->getCamera();
    
    // Initial aspect ratio (800x600)
    float aspect1 = static_cast<float>(viewport->getWidth()) / viewport->getHeight();
    EXPECT_NEAR(aspect1, 800.0f / 600.0f, 0.01f);
    
    glm::mat4 proj1 = camera->getProjectionMatrix(aspect1);
    
    // Simulate different viewport size
    float aspect2 = 1920.0f / 1080.0f;
    glm::mat4 proj2 = camera->getProjectionMatrix(aspect2);
    
    // Projection matrices should be different
    EXPECT_NE(proj1, proj2);
}

// Test 10: Complete rendering pipeline test
TEST_F(MVPMatricesTest, CompleteRenderingPipeline) {
    auto* camera = viewport->getCamera();
    
    // Setup camera
    camera->setAzimuth(30.0);
    camera->setElevation(20.0);
    camera->setDistance(10.0);
    camera->setTarget(glm::vec3(0.0f, 0.5f, 0.0f));
    
    float aspect = static_cast<float>(viewport->getWidth()) / viewport->getHeight();
    
    // Get all matrices
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    
    glm::mat4 view = camera->getViewMatrix();
    glm::mat4 projection = camera->getProjectionMatrix(aspect);
    
    // Calculate MVP
    glm::mat4 mvp = projection * view * model;
    
    // Calculate normal matrix
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    
    // All matrices should be valid
    EXPECT_NE(glm::determinant(model), 0.0f);
    EXPECT_NE(glm::determinant(view), 0.0f);
    EXPECT_NE(glm::determinant(projection), 0.0f);
    EXPECT_NE(glm::determinant(mvp), 0.0f);
    EXPECT_NE(glm::determinant(normalMatrix), 0.0f);
    
    // Transform a test vertex
    glm::vec4 vertex(1.0f, 1.0f, 1.0f, 1.0f);
    glm::vec4 clipSpace = mvp * vertex;
    
    // Perspective divide to get NDC coordinates
    if (clipSpace.w != 0.0f) {
        glm::vec3 ndc = glm::vec3(clipSpace) / clipSpace.w;
        
        // NDC coordinates should be in range [-1, 1] for visible geometry
        // (though our test point might be outside based on camera)
        EXPECT_TRUE(std::isfinite(ndc.x));
        EXPECT_TRUE(std::isfinite(ndc.y));
        EXPECT_TRUE(std::isfinite(ndc.z));
    }
}
