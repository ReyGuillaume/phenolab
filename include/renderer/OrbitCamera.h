#ifndef PHENOLAB_ORBITCAMERA_H
#define PHENOLAB_ORBITCAMERA_H

#include <glm/glm.hpp>

namespace phenolab {

/**
 * @brief Orbital camera implementation for 3D scene navigation
 * 
 * This camera orbits around a target point using spherical coordinates (azimuth, elevation, distance).
 * It provides natural controls for inspecting 3D objects from all angles.
 */
class OrbitCamera {
public:
    /**
     * @brief Construct camera with default parameters
     */
    OrbitCamera();

    /**
     * @brief Construct camera with specific parameters
     * @param target Point to orbit around (world space)
     * @param distance Distance from target
     * @param azimuth Horizontal rotation angle in degrees (yaw)
     * @param elevation Vertical rotation angle in degrees (pitch)
     */
    OrbitCamera(const glm::vec3& target, float distance, float azimuth, float elevation);

    // --- Getters ---

    /**
     * @brief Get camera position in world space
     */
    glm::vec3 getPosition() const;

    /**
     * @brief Get target point (center of orbit)
     */
    glm::vec3 getTarget() const { return target_; }

    /**
     * @brief Get distance from target
     */
    float getDistance() const { return distance_; }

    /**
     * @brief Get azimuth angle in degrees
     */
    float getAzimuth() const { return azimuth_; }

    /**
     * @brief Get elevation angle in degrees
     */
    float getElevation() const { return elevation_; }

    /**
     * @brief Get field of view in degrees
     */
    float getFOV() const { return fov_; }

    /**
     * @brief Get near plane distance
     */
    float getNearPlane() const { return nearPlane_; }

    /**
     * @brief Get far plane distance
     */
    float getFarPlane() const { return farPlane_; }

    // --- Setters ---

    /**
     * @brief Set target point
     */
    void setTarget(const glm::vec3& target) { target_ = target; }

    /**
     * @brief Set distance from target (clamped to valid range)
     */
    void setDistance(float distance);

    /**
     * @brief Set azimuth angle in degrees
     */
    void setAzimuth(float azimuth);

    /**
     * @brief Set elevation angle in degrees (clamped to [-89, 89])
     */
    void setElevation(float elevation);

    /**
     * @brief Set field of view in degrees
     */
    void setFOV(float fov) { fov_ = fov; }

    /**
     * @brief Set near and far plane distances
     */
    void setClippingPlanes(float nearPlane, float farPlane) {
        nearPlane_ = nearPlane;
        farPlane_ = farPlane;
    }

    // --- Matrix calculations ---

    /**
     * @brief Get view matrix (world to camera space)
     */
    glm::mat4 getViewMatrix() const;

    /**
     * @brief Get projection matrix (camera to clip space)
     * @param aspectRatio Width / height ratio
     */
    glm::mat4 getProjectionMatrix(float aspectRatio) const;

    // --- Camera controls ---

    /**
     * @brief Rotate camera around target
     * @param deltaAzimuth Change in azimuth (degrees)
     * @param deltaElevation Change in elevation (degrees)
     */
    void rotate(float deltaAzimuth, float deltaElevation);

    /**
     * @brief Zoom camera (change distance)
     * @param deltaDistance Change in distance (positive = zoom out)
     */
    void zoom(float deltaDistance);

    /**
     * @brief Pan camera (move target in screen space)
     * @param deltaX Horizontal movement
     * @param deltaY Vertical movement
     */
    void pan(float deltaX, float deltaY);

    /**
     * @brief Reset camera to default position
     */
    void reset();

    /**
     * @brief Frame object with given bounding sphere
     * @param center Center of object
     * @param radius Radius of bounding sphere
     */
    void frameObject(const glm::vec3& center, float radius);

private:
    glm::vec3 target_;      ///< Point to orbit around
    float distance_;        ///< Distance from target
    float azimuth_;         ///< Horizontal angle (degrees)
    float elevation_;       ///< Vertical angle (degrees)
    
    float fov_;             ///< Field of view (degrees)
    float nearPlane_;       ///< Near clipping plane
    float farPlane_;        ///< Far clipping plane

    // Constraints
    static constexpr float MIN_DISTANCE = 0.1f;
    static constexpr float MAX_DISTANCE = 1000.0f;
    static constexpr float MIN_ELEVATION = -89.0f;
    static constexpr float MAX_ELEVATION = 89.0f;

    // Default values
    static constexpr float DEFAULT_DISTANCE = 5.0f;
    static constexpr float DEFAULT_AZIMUTH = 0.0f;
    static constexpr float DEFAULT_ELEVATION = 30.0f;
    static constexpr float DEFAULT_FOV = 45.0f;
    static constexpr float DEFAULT_NEAR = 0.1f;
    static constexpr float DEFAULT_FAR = 1000.0f;

    /**
     * @brief Calculate up vector to avoid gimbal lock
     */
    glm::vec3 calculateUpVector() const;

    /**
     * @brief Clamp value to range
     */
    static float clamp(float value, float min, float max);
};

} // namespace phenolab

#endif // PHENOLAB_ORBITCAMERA_H
