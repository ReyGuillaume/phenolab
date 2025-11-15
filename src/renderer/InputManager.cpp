#include "renderer/InputManager.h"
#include <cmath>

namespace phenolab {

InputManager::InputManager() = default;

void InputManager::onMouseButtonDown(MouseButton button, double x, double y, bool shiftPressed) {
    // Update button states
    switch (button) {
        case MouseButton::Left:
            leftButtonDown_ = true;
            break;
        case MouseButton::Middle:
            middleButtonDown_ = true;
            break;
        case MouseButton::Right:
            rightButtonDown_ = true;
            break;
    }

    shiftPressed_ = shiftPressed;

    // Store initial position
    lastMouseX_ = x;
    lastMouseY_ = y;
    hasLastPosition_ = true;

    // Update control mode
    updateControlMode();
}

void InputManager::onMouseButtonUp(MouseButton button) {
    // Update button states
    switch (button) {
        case MouseButton::Left:
            leftButtonDown_ = false;
            break;
        case MouseButton::Middle:
            middleButtonDown_ = false;
            break;
        case MouseButton::Right:
            rightButtonDown_ = false;
            break;
    }

    // Update control mode
    updateControlMode();

    // Clear last position if no buttons pressed
    if (!leftButtonDown_ && !middleButtonDown_ && !rightButtonDown_) {
        hasLastPosition_ = false;
    }
}

bool InputManager::onMouseMove(double x, double y) {
    // Only handle if viewport is focused and we have a previous position
    if (!viewportFocused_ || !hasLastPosition_) {
        lastMouseX_ = x;
        lastMouseY_ = y;
        hasLastPosition_ = true;
        return false;
    }

    // Calculate delta
    double deltaX = x - lastMouseX_;
    double deltaY = y - lastMouseY_;

    // Update last position
    lastMouseX_ = x;
    lastMouseY_ = y;

    // Handle based on control mode
    bool handled = false;

    if (mode_ == ControlMode::Rotate && rotateCallback_) {
        // Convert pixel delta to degrees
        double deltaAzimuth = deltaX * rotateSensitivity_;
        double deltaElevation = -deltaY * rotateSensitivity_;  // Invert Y for intuitive up/down
        rotateCallback_(deltaAzimuth, deltaElevation);
        handled = true;
    } else if (mode_ == ControlMode::Pan && panCallback_) {
        // Normalize delta to viewport coordinates
        double normalizedDeltaX = deltaX * panSensitivity_;
        double normalizedDeltaY = deltaY * panSensitivity_;
        panCallback_(normalizedDeltaX, normalizedDeltaY);
        handled = true;
    }

    return handled;
}

bool InputManager::onMouseScroll(double yOffset) {
    // Only handle if viewport is focused
    if (!viewportFocused_) {
        return false;
    }

    // Call zoom callback if set
    if (zoomCallback_) {
        double zoomDelta = -yOffset * zoomSensitivity_;  // Negative for natural scroll direction
        zoomCallback_(zoomDelta);
        return true;
    }

    return false;
}

void InputManager::setViewportFocused(bool focused) {
    viewportFocused_ = focused;

    // Reset state when losing focus
    if (!focused) {
        leftButtonDown_ = false;
        middleButtonDown_ = false;
        rightButtonDown_ = false;
        shiftPressed_ = false;
        hasLastPosition_ = false;
        updateControlMode();
    }
}

void InputManager::reset() {
    leftButtonDown_ = false;
    middleButtonDown_ = false;
    rightButtonDown_ = false;
    shiftPressed_ = false;
    hasLastPosition_ = false;
    mode_ = ControlMode::None;
}

void InputManager::updateControlMode() {
    // Determine mode based on button states
    if (leftButtonDown_ && shiftPressed_) {
        mode_ = ControlMode::Pan;
    } else if (leftButtonDown_) {
        mode_ = ControlMode::Rotate;
    } else if (middleButtonDown_) {
        mode_ = ControlMode::Pan;
    } else {
        mode_ = ControlMode::None;
    }
}

} // namespace phenolab
