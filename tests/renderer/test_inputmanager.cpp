#include <gtest/gtest.h>
#include "renderer/InputManager.h"

using namespace phenolab;

class InputManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        inputManager = std::make_unique<InputManager>();
    }

    std::unique_ptr<InputManager> inputManager;

    // Helper callback trackers
    struct RotateTracker {
        int callCount = 0;
        double lastAzimuth = 0.0;
        double lastElevation = 0.0;
        void operator()(double azimuth, double elevation) {
            callCount++;
            lastAzimuth = azimuth;
            lastElevation = elevation;
        }
    };

    struct ZoomTracker {
        int callCount = 0;
        double lastDelta = 0.0;
        void operator()(double delta) {
            callCount++;
            lastDelta = delta;
        }
    };

    struct PanTracker {
        int callCount = 0;
        double lastDeltaX = 0.0;
        double lastDeltaY = 0.0;
        void operator()(double deltaX, double deltaY) {
            callCount++;
            lastDeltaX = deltaX;
            lastDeltaY = deltaY;
        }
    };
};

// Test 1: Default construction and initial state
TEST_F(InputManagerTest, DefaultConstruction) {
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
    EXPECT_FALSE(inputManager->isViewportFocused());
    EXPECT_DOUBLE_EQ(inputManager->getRotateSensitivity(), 0.5);
    EXPECT_DOUBLE_EQ(inputManager->getZoomSensitivity(), 0.1);
    EXPECT_DOUBLE_EQ(inputManager->getPanSensitivity(), 0.002);
}

// Test 2: Viewport focus state
TEST_F(InputManagerTest, ViewportFocus) {
    EXPECT_FALSE(inputManager->isViewportFocused());

    inputManager->setViewportFocused(true);
    EXPECT_TRUE(inputManager->isViewportFocused());

    inputManager->setViewportFocused(false);
    EXPECT_FALSE(inputManager->isViewportFocused());
}

// Test 3: Left click activates rotate mode
TEST_F(InputManagerTest, LeftClickRotateMode) {
    inputManager->setViewportFocused(true);

    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::Rotate);

    inputManager->onMouseButtonUp(InputManager::MouseButton::Left);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
}

// Test 4: Middle click activates pan mode
TEST_F(InputManagerTest, MiddleClickPanMode) {
    inputManager->setViewportFocused(true);

    inputManager->onMouseButtonDown(InputManager::MouseButton::Middle, 100.0, 100.0, false);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::Pan);

    inputManager->onMouseButtonUp(InputManager::MouseButton::Middle);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
}

// Test 5: Shift + Left click activates pan mode
TEST_F(InputManagerTest, ShiftLeftClickPanMode) {
    inputManager->setViewportFocused(true);

    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, true);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::Pan);

    inputManager->onMouseButtonUp(InputManager::MouseButton::Left);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
}

// Test 6: Rotation callback triggered on drag
TEST_F(InputManagerTest, RotationCallback) {
    inputManager->setViewportFocused(true);

    RotateTracker tracker;
    inputManager->setRotateCallback(std::ref(tracker));

    // Start rotation
    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    EXPECT_EQ(tracker.callCount, 0);  // No movement yet

    // Drag mouse
    bool handled = inputManager->onMouseMove(150.0, 80.0);
    EXPECT_TRUE(handled);
    EXPECT_EQ(tracker.callCount, 1);

    // deltaX = 50 * 0.5 = 25 degrees azimuth
    // deltaY = -20 (inverted) * 0.5 = 10 degrees elevation
    EXPECT_DOUBLE_EQ(tracker.lastAzimuth, 25.0);
    EXPECT_DOUBLE_EQ(tracker.lastElevation, 10.0);
}

// Test 7: Zoom callback triggered on scroll
TEST_F(InputManagerTest, ZoomCallback) {
    inputManager->setViewportFocused(true);

    ZoomTracker tracker;
    inputManager->setZoomCallback(std::ref(tracker));

    // Scroll up (zoom in)
    bool handled = inputManager->onMouseScroll(1.0);
    EXPECT_TRUE(handled);
    EXPECT_EQ(tracker.callCount, 1);
    EXPECT_DOUBLE_EQ(tracker.lastDelta, -0.1);  // Negative for zoom in

    // Scroll down (zoom out)
    handled = inputManager->onMouseScroll(-2.0);
    EXPECT_TRUE(handled);
    EXPECT_EQ(tracker.callCount, 2);
    EXPECT_DOUBLE_EQ(tracker.lastDelta, 0.2);  // Positive for zoom out
}

// Test 8: Pan callback triggered on middle drag
TEST_F(InputManagerTest, PanCallback) {
    inputManager->setViewportFocused(true);

    PanTracker tracker;
    inputManager->setPanCallback(std::ref(tracker));

    // Start pan
    inputManager->onMouseButtonDown(InputManager::MouseButton::Middle, 100.0, 100.0, false);
    EXPECT_EQ(tracker.callCount, 0);

    // Drag mouse
    bool handled = inputManager->onMouseMove(120.0, 90.0);
    EXPECT_TRUE(handled);
    EXPECT_EQ(tracker.callCount, 1);

    // deltaX = 20 * 0.002 = 0.04
    // deltaY = -10 * 0.002 = -0.02
    EXPECT_DOUBLE_EQ(tracker.lastDeltaX, 0.04);
    EXPECT_DOUBLE_EQ(tracker.lastDeltaY, -0.02);
}

// Test 9: Input ignored when viewport not focused
TEST_F(InputManagerTest, InputIgnoredWithoutFocus) {
    inputManager->setViewportFocused(false);

    RotateTracker rotateTracker;
    ZoomTracker zoomTracker;
    PanTracker panTracker;

    inputManager->setRotateCallback(std::ref(rotateTracker));
    inputManager->setZoomCallback(std::ref(zoomTracker));
    inputManager->setPanCallback(std::ref(panTracker));

    // Try rotation
    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    bool handled = inputManager->onMouseMove(150.0, 100.0);
    EXPECT_FALSE(handled);
    EXPECT_EQ(rotateTracker.callCount, 0);

    // Try zoom
    handled = inputManager->onMouseScroll(1.0);
    EXPECT_FALSE(handled);
    EXPECT_EQ(zoomTracker.callCount, 0);
}

// Test 10: Losing focus resets state
TEST_F(InputManagerTest, LosingFocusResetsState) {
    inputManager->setViewportFocused(true);

    // Start rotation
    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::Rotate);

    // Lose focus
    inputManager->setViewportFocused(false);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);
}

// Test 11: Custom sensitivity settings
TEST_F(InputManagerTest, CustomSensitivity) {
    inputManager->setViewportFocused(true);

    // Set custom sensitivities
    inputManager->setRotateSensitivity(1.0);
    inputManager->setZoomSensitivity(0.5);
    inputManager->setPanSensitivity(0.001);

    EXPECT_DOUBLE_EQ(inputManager->getRotateSensitivity(), 1.0);
    EXPECT_DOUBLE_EQ(inputManager->getZoomSensitivity(), 0.5);
    EXPECT_DOUBLE_EQ(inputManager->getPanSensitivity(), 0.001);

    // Test rotation with custom sensitivity
    RotateTracker tracker;
    inputManager->setRotateCallback(std::ref(tracker));

    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    inputManager->onMouseMove(110.0, 100.0);

    // deltaX = 10 * 1.0 = 10 degrees (not 5 with default 0.5)
    EXPECT_DOUBLE_EQ(tracker.lastAzimuth, 10.0);
}

// Test 12: Reset clears all state
TEST_F(InputManagerTest, ResetClearsState) {
    inputManager->setViewportFocused(true);

    // Start rotation
    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::Rotate);

    // Reset
    inputManager->reset();
    EXPECT_EQ(inputManager->getControlMode(), InputManager::ControlMode::None);

    // Mouse move should not trigger anything
    RotateTracker tracker;
    inputManager->setRotateCallback(std::ref(tracker));
    bool handled = inputManager->onMouseMove(150.0, 100.0);
    EXPECT_FALSE(handled);
    EXPECT_EQ(tracker.callCount, 0);
}

// Test 13: Move semantics
TEST_F(InputManagerTest, MoveSemantics) {
    inputManager->setViewportFocused(true);
    inputManager->setRotateSensitivity(2.0);

    // Move constructor
    InputManager moved(std::move(*inputManager));
    EXPECT_TRUE(moved.isViewportFocused());
    EXPECT_DOUBLE_EQ(moved.getRotateSensitivity(), 2.0);

    // Move assignment
    InputManager another;
    another = std::move(moved);
    EXPECT_TRUE(another.isViewportFocused());
    EXPECT_DOUBLE_EQ(another.getRotateSensitivity(), 2.0);
}

// Test 14: Integration test with OrbitCamera
TEST_F(InputManagerTest, IntegrationWithOrbitCamera) {
    inputManager->setViewportFocused(true);

    // Track cumulative rotation
    double totalAzimuth = 0.0;
    double totalElevation = 0.0;

    inputManager->setRotateCallback([&](double deltaAz, double deltaEl) {
        totalAzimuth += deltaAz;
        totalElevation += deltaEl;
    });

    // Simulate circular mouse motion
    inputManager->onMouseButtonDown(InputManager::MouseButton::Left, 100.0, 100.0, false);
    inputManager->onMouseMove(110.0, 100.0);  // Right
    inputManager->onMouseMove(110.0, 90.0);   // Up
    inputManager->onMouseMove(100.0, 90.0);   // Left
    inputManager->onMouseMove(100.0, 100.0);  // Down

    // Should have rotated in a square pattern
    EXPECT_NEAR(totalAzimuth, 0.0, 1.0);  // Net azimuth near zero
    EXPECT_NEAR(totalElevation, 0.0, 1.0);  // Net elevation near zero
}
