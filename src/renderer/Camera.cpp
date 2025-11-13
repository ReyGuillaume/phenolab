// Camera.cpp - Phase 4.1: Camera implementation
#include "renderer/Camera.h"
#include <cmath>
#include <algorithm>

namespace phenolab {

namespace {
    const float PI = 3.14159265358979323846f;
    
    // Utilitaire pour créer une matrice identité 4x4
    void identity4x4(float* m) {
        for (int i = 0; i < 16; ++i) m[i] = 0.0f;
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
    
    // Multiplication de matrices 4x4
    void multiply4x4(const float* a, const float* b, float* result) {
        float temp[16];
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                temp[i * 4 + j] = 0.0f;
                for (int k = 0; k < 4; ++k) {
                    temp[i * 4 + j] += a[i * 4 + k] * b[k * 4 + j];
                }
            }
        }
        for (int i = 0; i < 16; ++i) result[i] = temp[i];
    }
    
    // Normaliser un vecteur 3D
    void normalize3(float* v) {
        float len = std::sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
        if (len > 1e-6f) {
            v[0] /= len;
            v[1] /= len;
            v[2] /= len;
        }
    }
    
    // Produit vectoriel
    void cross3(const float* a, const float* b, float* result) {
        result[0] = a[1] * b[2] - a[2] * b[1];
        result[1] = a[2] * b[0] - a[0] * b[2];
        result[2] = a[0] * b[1] - a[1] * b[0];
    }
}

Camera::Camera()
    : target_{0.0f, 0.0f, 0.0f}
    , azimuth_(PI * 0.25f)      // 45 degrés
    , elevation_(PI * 0.25f)    // 45 degrés
    , distance_(5.0f)
    , fov_(45.0f)
    , nearPlane_(0.1f)
    , farPlane_(100.0f)
    , position_{0.0f, 0.0f, 0.0f}
    , positionDirty_(true) {
}

void Camera::rotate(float deltaAzimuth, float deltaElevation) {
    azimuth_ += deltaAzimuth;
    elevation_ += deltaElevation;
    
    // Limiter l'élévation pour éviter le gimbal lock
    const float maxElevation = PI * 0.49f;
    elevation_ = std::clamp(elevation_, -maxElevation, maxElevation);
    
    // Normaliser l'azimuth
    while (azimuth_ > 2.0f * PI) azimuth_ -= 2.0f * PI;
    while (azimuth_ < 0.0f) azimuth_ += 2.0f * PI;
    
    positionDirty_ = true;
}

void Camera::zoom(float delta) {
    distance_ *= (1.0f - delta * 0.1f);
    distance_ = std::clamp(distance_, 0.5f, 50.0f);
    positionDirty_ = true;
}

void Camera::pan(float deltaX, float deltaY) {
    // Calculer les vecteurs right et up
    updatePosition();
    
    float forward[3] = {
        target_[0] - position_[0],
        target_[1] - position_[1],
        target_[2] - position_[2]
    };
    normalize3(forward);
    
    float worldUp[3] = {0.0f, 1.0f, 0.0f};
    float right[3];
    cross3(forward, worldUp, right);
    normalize3(right);
    
    float up[3];
    cross3(right, forward, up);
    normalize3(up);
    
    // Déplacer le target
    float panSpeed = distance_ * 0.001f;
    target_[0] += right[0] * deltaX * panSpeed + up[0] * deltaY * panSpeed;
    target_[1] += right[1] * deltaX * panSpeed + up[1] * deltaY * panSpeed;
    target_[2] += right[2] * deltaX * panSpeed + up[2] * deltaY * panSpeed;
    
    positionDirty_ = true;
}

void Camera::reset() {
    target_ = {0.0f, 0.0f, 0.0f};
    azimuth_ = PI * 0.25f;
    elevation_ = PI * 0.25f;
    distance_ = 5.0f;
    positionDirty_ = true;
}

void Camera::updatePosition() {
    if (!positionDirty_) return;
    
    // Coordonnées sphériques vers cartésiennes
    float x = distance_ * std::cos(elevation_) * std::cos(azimuth_);
    float y = distance_ * std::sin(elevation_);
    float z = distance_ * std::cos(elevation_) * std::sin(azimuth_);
    
    position_[0] = target_[0] + x;
    position_[1] = target_[1] + y;
    position_[2] = target_[2] + z;
    
    positionDirty_ = false;
}

std::array<float, 3> Camera::getPosition() const {
    const_cast<Camera*>(this)->updatePosition();
    return position_;
}

void Camera::getViewMatrix(float* matrix) const {
    const_cast<Camera*>(this)->updatePosition();
    
    // Look-at matrix
    float forward[3] = {
        target_[0] - position_[0],
        target_[1] - position_[1],
        target_[2] - position_[2]
    };
    normalize3(forward);
    
    float worldUp[3] = {0.0f, 1.0f, 0.0f};
    float right[3];
    cross3(forward, worldUp, right);
    normalize3(right);
    
    float up[3];
    cross3(right, forward, up);
    
    // Construire la matrice de vue
    identity4x4(matrix);
    
    matrix[0] = right[0];
    matrix[4] = right[1];
    matrix[8] = right[2];
    
    matrix[1] = up[0];
    matrix[5] = up[1];
    matrix[9] = up[2];
    
    matrix[2] = -forward[0];
    matrix[6] = -forward[1];
    matrix[10] = -forward[2];
    
    matrix[12] = -(right[0] * position_[0] + right[1] * position_[1] + right[2] * position_[2]);
    matrix[13] = -(up[0] * position_[0] + up[1] * position_[1] + up[2] * position_[2]);
    matrix[14] = forward[0] * position_[0] + forward[1] * position_[1] + forward[2] * position_[2];
}

void Camera::getProjectionMatrix(float* matrix, float aspectRatio) const {
    // Matrice de projection perspective
    float fovRad = fov_ * PI / 180.0f;
    float tanHalfFov = std::tan(fovRad / 2.0f);
    
    identity4x4(matrix);
    
    matrix[0] = 1.0f / (aspectRatio * tanHalfFov);
    matrix[5] = 1.0f / tanHalfFov;
    matrix[10] = -(farPlane_ + nearPlane_) / (farPlane_ - nearPlane_);
    matrix[11] = -1.0f;
    matrix[14] = -(2.0f * farPlane_ * nearPlane_) / (farPlane_ - nearPlane_);
    matrix[15] = 0.0f;
}

void Camera::setTarget(float x, float y, float z) {
    target_ = {x, y, z};
    positionDirty_ = true;
}

void Camera::setDistance(float dist) {
    distance_ = std::clamp(dist, 0.5f, 50.0f);
    positionDirty_ = true;
}

void Camera::setFOV(float fov) {
    fov_ = std::clamp(fov, 10.0f, 120.0f);
}

void Camera::setClipPlanes(float near, float far) {
    nearPlane_ = near;
    farPlane_ = far;
}

} // namespace phenolab
