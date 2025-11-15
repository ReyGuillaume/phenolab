#include "renderer/OrbitCamera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <algorithm>

namespace phenolab {

OrbitCamera::OrbitCamera()
    : target_(0.0f, 0.0f, 0.0f)
    , distance_(DEFAULT_DISTANCE)
    , azimuth_(DEFAULT_AZIMUTH)
    , elevation_(DEFAULT_ELEVATION)
    , fov_(DEFAULT_FOV)
    , nearPlane_(DEFAULT_NEAR)
    , farPlane_(DEFAULT_FAR)
{
}

OrbitCamera::OrbitCamera(const glm::vec3& target, float distance, float azimuth, float elevation)
    : target_(target)
    , distance_(clamp(distance, MIN_DISTANCE, MAX_DISTANCE))
    , azimuth_(azimuth)
    , elevation_(clamp(elevation, MIN_ELEVATION, MAX_ELEVATION))
    , fov_(DEFAULT_FOV)
    , nearPlane_(DEFAULT_NEAR)
    , farPlane_(DEFAULT_FAR)
{
}

glm::vec3 OrbitCamera::getPosition() const {
    // Convert spherical coordinates (azimuth, elevation, distance) to Cartesian
    float azimuthRad = glm::radians(azimuth_);
    float elevationRad = glm::radians(elevation_);

    // Spherical to Cartesian conversion
    // x = distance * cos(elevation) * sin(azimuth)
    // y = distance * sin(elevation)
    // z = distance * cos(elevation) * cos(azimuth)
    float x = distance_ * std::cos(elevationRad) * std::sin(azimuthRad);
    float y = distance_ * std::sin(elevationRad);
    float z = distance_ * std::cos(elevationRad) * std::cos(azimuthRad);

    return target_ + glm::vec3(x, y, z);
}

void OrbitCamera::setDistance(float distance) {
    distance_ = clamp(distance, MIN_DISTANCE, MAX_DISTANCE);
}

void OrbitCamera::setAzimuth(float azimuth) {
    azimuth_ = azimuth;
    // Normalize to [0, 360) for consistency (optional)
    while (azimuth_ < 0.0f) azimuth_ += 360.0f;
    while (azimuth_ >= 360.0f) azimuth_ -= 360.0f;
}

void OrbitCamera::setElevation(float elevation) {
    elevation_ = clamp(elevation, MIN_ELEVATION, MAX_ELEVATION);
}

glm::mat4 OrbitCamera::getViewMatrix() const {
    glm::vec3 position = getPosition();
    glm::vec3 up = calculateUpVector();
    
    return glm::lookAt(position, target_, up);
}

glm::mat4 OrbitCamera::getProjectionMatrix(float aspectRatio) const {
    return glm::perspective(glm::radians(fov_), aspectRatio, nearPlane_, farPlane_);
}

void OrbitCamera::rotate(float deltaAzimuth, float deltaElevation) {
    setAzimuth(azimuth_ + deltaAzimuth);
    setElevation(elevation_ + deltaElevation);
}

void OrbitCamera::zoom(float deltaDistance) {
    setDistance(distance_ + deltaDistance);
}

void OrbitCamera::pan(float deltaX, float deltaY) {
    // Calculate camera's right and up vectors in world space
    glm::vec3 position = getPosition();
    glm::vec3 forward = glm::normalize(target_ - position);
    glm::vec3 right = glm::normalize(glm::cross(forward, calculateUpVector()));
    glm::vec3 up = glm::cross(right, forward);

    // Pan speed scales with distance (further = faster pan)
    float panSpeed = distance_ * 0.001f;

    // Move target in screen space
    target_ += right * deltaX * panSpeed;
    target_ += up * deltaY * panSpeed;
}

void OrbitCamera::reset() {
    target_ = glm::vec3(0.0f, 0.0f, 0.0f);
    distance_ = DEFAULT_DISTANCE;
    azimuth_ = DEFAULT_AZIMUTH;
    elevation_ = DEFAULT_ELEVATION;
}

void OrbitCamera::frameObject(const glm::vec3& center, float radius) {
    target_ = center;
    
    // Calculate distance to fit object in view
    // Using FOV to determine how far back we need to be
    float halfFOV = glm::radians(fov_ * 0.5f);
    float distanceToFit = radius / std::tan(halfFOV);
    
    // Add some margin (20%)
    distance_ = distanceToFit * 1.2f;
    distance_ = clamp(distance_, MIN_DISTANCE, MAX_DISTANCE);
}

glm::vec3 OrbitCamera::calculateUpVector() const {
    // Use world up vector unless we're looking straight up/down
    // In which case, use a different vector to avoid gimbal lock
    
    if (std::abs(elevation_) > 85.0f) {
        // Near vertical view - use forward vector component
        float azimuthRad = glm::radians(azimuth_);
        return glm::vec3(std::sin(azimuthRad), 0.0f, std::cos(azimuthRad));
    }
    
    // Standard world up
    return glm::vec3(0.0f, 1.0f, 0.0f);
}

float OrbitCamera::clamp(float value, float min, float max) {
    return std::max(min, std::min(max, value));
}

} // namespace phenolab
