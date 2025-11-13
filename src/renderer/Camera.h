// Camera.h - Phase 4.1: Camera with orbital controls
#ifndef PHENOLAB_CAMERA_H
#define PHENOLAB_CAMERA_H

#include <array>

namespace phenolab {

class Camera {
public:
    Camera();
    
    // Contrôles
    void rotate(float deltaAzimuth, float deltaElevation);
    void zoom(float delta);
    void pan(float deltaX, float deltaY);
    void reset();
    
    // Getters pour matrices
    void getViewMatrix(float* matrix) const;
    void getProjectionMatrix(float* matrix, float aspectRatio) const;
    
    // Getters pour paramètres
    std::array<float, 3> getPosition() const;
    std::array<float, 3> getTarget() const { return target_; }
    float getDistance() const { return distance_; }
    
    // Setters
    void setTarget(float x, float y, float z);
    void setDistance(float dist);
    void setFOV(float fov);
    void setClipPlanes(float near, float far);
    
private:
    void updatePosition();
    
    // Paramètres orbitaux
    std::array<float, 3> target_;  // Point regardé
    float azimuth_;                // Angle horizontal (radians)
    float elevation_;              // Angle vertical (radians)
    float distance_;               // Distance du target
    
    // Paramètres de projection
    float fov_;                    // Field of view (degrés)
    float nearPlane_;
    float farPlane_;
    
    // Position calculée
    mutable std::array<float, 3> position_;
    mutable bool positionDirty_;
};

} // namespace phenolab

#endif // PHENOLAB_CAMERA_H
