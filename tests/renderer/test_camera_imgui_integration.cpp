#include <gtest/gtest.h>
#include "ui/Viewport3D.h"
#include "renderer/OrbitCamera.h"
#include "renderer/InputManager.h"
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

using namespace PhenoLab;
using namespace phenolab;

class CameraImGuiIntegrationTest : public ::testing::Test {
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

        window = glfwCreateWindow(800, 600, "Test Window", nullptr, nullptr);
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

// Test 1: Viewport has camera and input manager after construction
TEST_F(CameraImGuiIntegrationTest, HasCameraAndInputManager) {
    ASSERT_NE(viewport->getCamera(), nullptr);
    ASSERT_NE(viewport->getInputManager(), nullptr);
}

// Test 2: Camera starts with default values
TEST_F(CameraImGuiIntegrationTest, CameraDefaultValues) {
    auto* camera = viewport->getCamera();
    
    EXPECT_DOUBLE_EQ(camera->getAzimuth(), 0.0);
    EXPECT_DOUBLE_EQ(camera->getElevation(), 30.0);
    EXPECT_DOUBLE_EQ(camera->getDistance(), 5.0);
    EXPECT_EQ(camera->getTarget(), glm::vec3(0.0f, 0.0f, 0.0f));
}

// Test 3: InputManager starts with no focus
TEST_F(CameraImGuiIntegrationTest, InputManagerDefaultState) {
    auto* inputManager = viewport->getInputManager();
    
    EXPECT_FALSE(inputManager->isViewportFocused());
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
}

// Test 4: Camera can be manipulated directly
TEST_F(CameraImGuiIntegrationTest, DirectCameraManipulation) {
    auto* camera = viewport->getCamera();
    
    camera->setAzimuth(45.0);
    camera->setElevation(20.0);
    camera->setDistance(10.0);
    
    EXPECT_DOUBLE_EQ(camera->getAzimuth(), 45.0);
    EXPECT_DOUBLE_EQ(camera->getElevation(), 20.0);
    EXPECT_DOUBLE_EQ(camera->getDistance(), 10.0);
}

// Test 5: InputManager callbacks trigger camera updates
TEST_F(CameraImGuiIntegrationTest, InputCallbacksTriggerCameraUpdates) {
    auto* camera = viewport->getCamera();
    auto* inputManager = viewport->getInputManager();
    
    // Store initial values
    double initialAzimuth = camera->getAzimuth();
    double initialElevation = camera->getElevation();
    double initialDistance = camera->getDistance();
    glm::vec3 initialTarget = camera->getTarget();
    
    // Enable viewport focus
    inputManager->setViewportFocused(true);
    
    // Test rotation callback
    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    inputManager->onMouseMove(110.0, 95.0);
    
    EXPECT_NE(camera->getAzimuth(), initialAzimuth);
    EXPECT_NE(camera->getElevation(), initialElevation);
    EXPECT_DOUBLE_EQ(camera->getDistance(), initialDistance);  // Distance unchanged
    
    inputManager->onMouseButtonUp(InputManager::MouseButton::Left);
    
    // Test zoom callback
    double azimuthAfterRotate = camera->getAzimuth();
    inputManager->onMouseScroll(1.0);
    
    EXPECT_NE(camera->getDistance(), initialDistance);
    EXPECT_DOUBLE_EQ(camera->getAzimuth(), azimuthAfterRotate);  // Azimuth unchanged
    
    // Test pan callback
    inputManager->onMouseButtonDown(InputManager::MouseButton::Middle, 100.0, 100.0, false);
    inputManager->onMouseMove(110.0, 110.0);
    
    EXPECT_NE(camera->getTarget(), initialTarget);
}

// Test 6: Camera debug panel visibility toggle
TEST_F(CameraImGuiIntegrationTest, CameraDebugPanelToggle) {
    EXPECT_TRUE(viewport->isShowingCameraDebug());  // Default is true
    
    viewport->setShowCameraDebug(false);
    EXPECT_FALSE(viewport->isShowingCameraDebug());
    
    viewport->setShowCameraDebug(true);
    EXPECT_TRUE(viewport->isShowingCameraDebug());
}

// Test 7: Camera reset functionality
TEST_F(CameraImGuiIntegrationTest, CameraResetFunctionality) {
    auto* camera = viewport->getCamera();
    
    // Modify camera
    camera->setAzimuth(90.0);
    camera->setElevation(45.0);
    camera->setDistance(15.0);
    camera->pan(5.0, 5.0);
    
    EXPECT_NE(camera->getAzimuth(), 0.0);
    EXPECT_NE(camera->getElevation(), 30.0);
    EXPECT_NE(camera->getDistance(), 5.0);
    
    // Reset
    camera->reset();
    
    EXPECT_DOUBLE_EQ(camera->getAzimuth(), 0.0);
    EXPECT_DOUBLE_EQ(camera->getElevation(), 30.0);
    EXPECT_DOUBLE_EQ(camera->getDistance(), 5.0);
    EXPECT_EQ(camera->getTarget(), glm::vec3(0.0f, 0.0f, 0.0f));
}

// Test 8: Camera frame object functionality
TEST_F(CameraImGuiIntegrationTest, CameraFrameObject) {
    auto* camera = viewport->getCamera();
    
    // Frame an object at a specific position with specific radius
    glm::vec3 objectCenter(5.0f, 3.0f, -2.0f);
    float objectRadius = 8.0f;
    
    camera->frameObject(objectCenter, objectRadius);
    
    // Target should be at object center
    EXPECT_EQ(camera->getTarget(), objectCenter);
    
    // Distance should be calculated to fit the object (radius / tan(FOV/2) * 1.2)
    // FOV default is 45°, so tan(22.5°) ≈ 0.4142
    // Expected distance ≈ 8.0 / 0.4142 * 1.2 ≈ 23.16
    EXPECT_GT(camera->getDistance(), 20.0);
    EXPECT_LT(camera->getDistance(), 30.0);
}

// Test 9: InputManager sensitivity settings
TEST_F(CameraImGuiIntegrationTest, InputManagerSensitivitySettings) {
    auto* inputManager = viewport->getInputManager();
    
    // Default sensitivities
    EXPECT_DOUBLE_EQ(inputManager->getRotateSensitivity(), 0.5);
    EXPECT_DOUBLE_EQ(inputManager->getZoomSensitivity(), 0.1);
    EXPECT_DOUBLE_EQ(inputManager->getPanSensitivity(), 0.002);
    
    // Modify sensitivities
    inputManager->setRotateSensitivity(1.0);
    inputManager->setZoomSensitivity(0.2);
    inputManager->setPanSensitivity(0.005);
    
    EXPECT_DOUBLE_EQ(inputManager->getRotateSensitivity(), 1.0);
    EXPECT_DOUBLE_EQ(inputManager->getZoomSensitivity(), 0.2);
    EXPECT_DOUBLE_EQ(inputManager->getPanSensitivity(), 0.005);
}

// Test 10: Integration test - complete workflow
TEST_F(CameraImGuiIntegrationTest, CompleteWorkflow) {
    auto* camera = viewport->getCamera();
    auto* inputManager = viewport->getInputManager();
    
    // 1. Start with default camera
    EXPECT_DOUBLE_EQ(camera->getAzimuth(), 0.0);
    
    // 2. Enable viewport focus
    inputManager->setViewportFocused(true);
    EXPECT_TRUE(inputManager->isViewportFocused());
    
    // 3. Perform rotation
    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::Rotate);
    
    inputManager->onMouseMove(120.0, 90.0);
    double azimuthAfterRotate = camera->getAzimuth();
    EXPECT_GT(azimuthAfterRotate, 0.0);  // Azimuth increased
    
    inputManager->onMouseButtonUp(InputManager::MouseButton::Left);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
    
    // 4. Perform zoom
    double distanceBefore = camera->getDistance();
    inputManager->onMouseScroll(-1.0);  // Zoom out
    EXPECT_GT(camera->getDistance(), distanceBefore);
    
    // 5. Perform pan
    glm::vec3 targetBefore = camera->getTarget();
    inputManager->onMouseButtonDown(InputManager::MouseButton::Middle, 100.0, 100.0, false);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::Pan);
    
    inputManager->onMouseMove(110.0, 110.0);
    EXPECT_NE(camera->getTarget(), targetBefore);
    
    inputManager->onMouseButtonUp(InputManager::MouseButton::Middle);
    
    // 6. Frame an object
    camera->frameObject(glm::vec3(0.0f, 5.0f, 0.0f), 3.0f);
    EXPECT_EQ(camera->getTarget().y, 5.0f);
    
    // 7. Reset to defaults
    camera->reset();
    EXPECT_DOUBLE_EQ(camera->getAzimuth(), 0.0);
    EXPECT_EQ(camera->getTarget(), glm::vec3(0.0f, 0.0f, 0.0f));
    
    // 8. Lose focus
    inputManager->setViewportFocused(false);
    EXPECT_FALSE(inputManager->isViewportFocused());
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
}
