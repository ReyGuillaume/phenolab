#ifndef PHENOLAB_INPUT_MANAGER_H
#define PHENOLAB_INPUT_MANAGER_H

#include <functional>

namespace phenolab {

/**
 * @brief Manages mouse and keyboard input for camera controls
 * 
 * Handles mouse button states, motion tracking, and scroll events.
 * Provides callbacks for rotation, zoom, and pan operations.
 */
class InputManager {
public:
    /**
     * @brief Mouse button enumeration
     */
    enum class MouseButton {
        Left = 0,
        Middle = 1,
        Right = 2
    };

    /**
     * @brief Control mode enumeration
     */
    enum class ControlMode {
        None,
        Rotate,  // Left click + drag
        Pan,     // Middle click or Shift + Left click
        Zoom     // Scroll wheel
    };

    /**
     * @brief Callback types for camera controls
     */
    using RotateCallback = std::function<void(double deltaAzimuth, double deltaElevation)>;
    using ZoomCallback = std::function<void(double delta)>;
    using PanCallback = std::function<void(double deltaX, double deltaY)>;

    /**
     * @brief Constructor
     */
    InputManager();

    /**
     * @brief Destructor
     */
    ~InputManager() = default;

    // Non-copyable
    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;

    // Movable
    InputManager(InputManager&&) noexcept = default;
    InputManager& operator=(InputManager&&) noexcept = default;

    /**
     * @brief Handle mouse button press
     * @param button Button that was pressed
     * @param x Current mouse X position
     * @param y Current mouse Y position
     * @param shiftPressed Whether Shift key is pressed
     */
    void onMouseButtonDown(MouseButton button, double x, double y, bool shiftPressed = false);

    /**
     * @brief Handle mouse button release
     * @param button Button that was released
     */
    void onMouseButtonUp(MouseButton button);

    /**
     * @brief Handle mouse motion
     * @param x Current mouse X position
     * @param y Current mouse Y position
     * @return True if input was handled (camera moved)
     */
    bool onMouseMove(double x, double y);

    /**
     * @brief Handle mouse scroll
     * @param yOffset Scroll offset (positive = zoom in, negative = zoom out)
     * @return True if input was handled
     */
    bool onMouseScroll(double yOffset);

    /**
     * @brief Set viewport focus state
     * @param focused True if mouse is over viewport
     */
    void setViewportFocused(bool focused);

    /**
     * @brief Check if viewport is focused
     * @return True if viewport is focused
     */
    bool isViewportFocused() const { return viewportFocused_; }

    /**
     * @brief Get current control mode
     * @return Current control mode
     */
    ControlMode getControlMode() const { return mode_; }

    /**
     * @brief Set rotation callback
     * @param callback Function to call on rotation (deltaAzimuth, deltaElevation in degrees)
     */
    void setRotateCallback(RotateCallback callback) { rotateCallback_ = callback; }

    /**
     * @brief Set zoom callback
     * @param callback Function to call on zoom (delta distance)
     */
    void setZoomCallback(ZoomCallback callback) { zoomCallback_ = callback; }

    /**
     * @brief Set pan callback
     * @param callback Function to call on pan (deltaX, deltaY in normalized viewport coords)
     */
    void setPanCallback(PanCallback callback) { panCallback_ = callback; }

    /**
     * @brief Set rotation sensitivity
     * @param sensitivity Sensitivity factor (default 0.5 degrees per pixel)
     */
    void setRotateSensitivity(double sensitivity) { rotateSensitivity_ = sensitivity; }

    /**
     * @brief Set zoom sensitivity
     * @param sensitivity Sensitivity factor (default 0.1)
     */
    void setZoomSensitivity(double sensitivity) { zoomSensitivity_ = sensitivity; }

    /**
     * @brief Set pan sensitivity
     * @param sensitivity Sensitivity factor (default 0.002)
     */
    void setPanSensitivity(double sensitivity) { panSensitivity_ = sensitivity; }

    /**
     * @brief Get rotation sensitivity
     * @return Current rotation sensitivity
     */
    double getRotateSensitivity() const { return rotateSensitivity_; }

    /**
     * @brief Get zoom sensitivity
     * @return Current zoom sensitivity
     */
    double getZoomSensitivity() const { return zoomSensitivity_; }

    /**
     * @brief Get pan sensitivity
     * @return Current pan sensitivity
     */
    double getPanSensitivity() const { return panSensitivity_; }

    /**
     * @brief Reset input state (release all buttons, clear mode)
     */
    void reset();

private:
    // Mouse button states
    bool leftButtonDown_ = false;
    bool middleButtonDown_ = false;
    bool rightButtonDown_ = false;
    bool shiftPressed_ = false;

    // Mouse position tracking
    double lastMouseX_ = 0.0;
    double lastMouseY_ = 0.0;
    bool hasLastPosition_ = false;

    // Control state
    ControlMode mode_ = ControlMode::None;
    bool viewportFocused_ = false;

    // Sensitivity settings
    double rotateSensitivity_ = 0.5;  // degrees per pixel
    double zoomSensitivity_ = 0.1;
    double panSensitivity_ = 0.002;

    // Callbacks
    RotateCallback rotateCallback_;
    ZoomCallback zoomCallback_;
    PanCallback panCallback_;

    /**
     * @brief Update control mode based on button states
     */
    void updateControlMode();
};

} // namespace phenolab

#endif // PHENOLAB_INPUT_MANAGER_H
