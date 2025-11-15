#include <gtest/gtest.h>
#include "renderer/OrbitCamera.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

using namespace phenolab;

// Helper function to check if matrix is approximately equal
bool matrixApproxEqual(const glm::mat4& a, const glm::mat4& b, float epsilon = 1e-5f) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (std::abs(a[i][j] - b[i][j]) > epsilon) {
                return false;
            }
        }
    }
    return true;
}

// Helper function to check if vec3 is approximately equal
bool vec3ApproxEqual(const glm::vec3& a, const glm::vec3& b, float epsilon = 1e-5f) {
    return glm::length(a - b) < epsilon;
}

// --- Test 1: Default construction ---
TEST(OrbitCameraTest, DefaultConstruction) {
    OrbitCamera camera;

    EXPECT_EQ(camera.getTarget(), glm::vec3(0.0f, 0.0f, 0.0f));
    EXPECT_FLOAT_EQ(camera.getDistance(), 5.0f);
    EXPECT_FLOAT_EQ(camera.getAzimuth(), 0.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 30.0f);
    EXPECT_FLOAT_EQ(camera.getFOV(), 45.0f);
}

// --- Test 2: Parameterized construction ---
TEST(OrbitCameraTest, ParameterizedConstruction) {
    glm::vec3 target(1.0f, 2.0f, 3.0f);
    OrbitCamera camera(target, 10.0f, 45.0f, 60.0f);

    EXPECT_EQ(camera.getTarget(), target);
    EXPECT_FLOAT_EQ(camera.getDistance(), 10.0f);
    EXPECT_FLOAT_EQ(camera.getAzimuth(), 45.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 60.0f);
}

// --- Test 3: Position calculation (spherical to Cartesian) ---
TEST(OrbitCameraTest, PositionCalculation) {
    OrbitCamera camera(glm::vec3(0.0f), 5.0f, 0.0f, 0.0f);
    
    // Azimuth=0, Elevation=0 should place camera at (0, 0, 5) (looking down -Z)
    glm::vec3 pos = camera.getPosition();
    EXPECT_TRUE(vec3ApproxEqual(pos, glm::vec3(0.0f, 0.0f, 5.0f), 0.001f));

    // Azimuth=90, Elevation=0 should place camera at (5, 0, 0)
    camera.setAzimuth(90.0f);
    pos = camera.getPosition();
    EXPECT_TRUE(vec3ApproxEqual(pos, glm::vec3(5.0f, 0.0f, 0.0f), 0.001f));

    // Azimuth=0, Elevation=89 should place camera nearly straight up (clamped at 89)
    camera.setAzimuth(0.0f);
    camera.setElevation(89.0f);
    pos = camera.getPosition();
    // Should be very close to (0, 5, 0) but not exactly due to 89° limit
    EXPECT_NEAR(pos.y, 5.0f, 0.1f);
    EXPECT_NEAR(pos.x, 0.0f, 0.1f);
    EXPECT_NEAR(pos.z, 0.0f, 0.5f);
}

// --- Test 4: Elevation constraints ---
TEST(OrbitCameraTest, ElevationConstraints) {
    OrbitCamera camera;

    // Valid elevation
    camera.setElevation(45.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 45.0f);

    // Elevation too high (should clamp to 89)
    camera.setElevation(95.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 89.0f);

    // Elevation too low (should clamp to -89)
    camera.setElevation(-100.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), -89.0f);

    // Edge cases
    camera.setElevation(89.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 89.0f);
    
    camera.setElevation(-89.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), -89.0f);
}

// --- Test 5: Distance constraints ---
TEST(OrbitCameraTest, DistanceConstraints) {
    OrbitCamera camera;

    // Valid distance
    camera.setDistance(10.0f);
    EXPECT_FLOAT_EQ(camera.getDistance(), 10.0f);

    // Distance too small (should clamp to 0.1)
    camera.setDistance(0.05f);
    EXPECT_FLOAT_EQ(camera.getDistance(), 0.1f);

    // Distance too large (should clamp to 1000)
    camera.setDistance(2000.0f);
    EXPECT_FLOAT_EQ(camera.getDistance(), 1000.0f);

    // Negative distance (should clamp to 0.1)
    camera.setDistance(-5.0f);
    EXPECT_FLOAT_EQ(camera.getDistance(), 0.1f);
}

// --- Test 6: View matrix calculation ---
TEST(OrbitCameraTest, ViewMatrixCalculation) {
    OrbitCamera camera(glm::vec3(0.0f), 5.0f, 0.0f, 0.0f);
    
    glm::mat4 viewMatrix = camera.getViewMatrix();
    
    // View matrix should be valid (non-zero determinant)
    // For lookAt matrix, determinant should be 1 (orthonormal rotation + translation)
    float det = glm::determinant(viewMatrix);
    EXPECT_TRUE(std::abs(det) > 0.1f) << "View matrix has near-zero determinant";
    
    // Check that view matrix transforms camera position to origin
    glm::vec3 cameraPos = camera.getPosition();
    glm::vec4 transformedPos = viewMatrix * glm::vec4(cameraPos, 1.0f);
    
    // In view space, camera should be at origin (approximately)
    EXPECT_TRUE(vec3ApproxEqual(glm::vec3(transformedPos), glm::vec3(0.0f, 0.0f, 0.0f), 0.01f));
}

// --- Test 7: Projection matrix calculation ---
TEST(OrbitCameraTest, ProjectionMatrixCalculation) {
    OrbitCamera camera;
    
    float aspectRatio = 16.0f / 9.0f;
    glm::mat4 projMatrix = camera.getProjectionMatrix(aspectRatio);
    
    // Projection matrix should be valid
    float det = glm::determinant(projMatrix);
    EXPECT_TRUE(std::abs(det) > 0.1f) << "Projection matrix has near-zero determinant";
    
    // Compare with glm::perspective
    glm::mat4 expected = glm::perspective(
        glm::radians(45.0f),  // FOV
        aspectRatio,
        0.1f,                 // near
        1000.0f              // far
    );
    
    EXPECT_TRUE(matrixApproxEqual(projMatrix, expected, 1e-5f));
}

// --- Test 8: Rotation (orbit) ---
TEST(OrbitCameraTest, Rotation) {
    OrbitCamera camera(glm::vec3(0.0f), 5.0f, 0.0f, 0.0f);
    
    glm::vec3 initialPos = camera.getPosition();
    
    // Rotate azimuth 90 degrees
    camera.rotate(90.0f, 0.0f);
    EXPECT_FLOAT_EQ(camera.getAzimuth(), 90.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 0.0f);
    
    glm::vec3 newPos = camera.getPosition();
    EXPECT_FALSE(vec3ApproxEqual(initialPos, newPos, 0.01f)) << "Position should change after rotation";
    
    // Distance should remain constant
    EXPECT_FLOAT_EQ(glm::length(newPos - camera.getTarget()), 5.0f);
    
    // Rotate elevation
    camera.rotate(0.0f, 45.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 45.0f);
}

// --- Test 9: Zoom ---
TEST(OrbitCameraTest, Zoom) {
    OrbitCamera camera(glm::vec3(0.0f), 10.0f, 0.0f, 0.0f);
    
    // Zoom in (decrease distance)
    camera.zoom(-3.0f);
    EXPECT_FLOAT_EQ(camera.getDistance(), 7.0f);
    
    // Zoom out (increase distance)
    camera.zoom(5.0f);
    EXPECT_FLOAT_EQ(camera.getDistance(), 12.0f);
    
    // Zoom too close (should clamp)
    camera.setDistance(1.0f);
    camera.zoom(-2.0f);
    EXPECT_FLOAT_EQ(camera.getDistance(), 0.1f);
}

// --- Test 10: Pan ---
TEST(OrbitCameraTest, Pan) {
    OrbitCamera camera(glm::vec3(0.0f), 5.0f, 0.0f, 0.0f);
    
    glm::vec3 initialTarget = camera.getTarget();
    
    // Pan right
    camera.pan(100.0f, 0.0f);
    glm::vec3 newTarget = camera.getTarget();
    
    EXPECT_FALSE(vec3ApproxEqual(initialTarget, newTarget, 0.01f)) << "Target should move after pan";
    
    // Camera position should also move to maintain same relative position
    float distance = glm::length(camera.getPosition() - newTarget);
    EXPECT_NEAR(distance, 5.0f, 0.01f) << "Distance should remain constant after pan";
}

// --- Test 11: Reset ---
TEST(OrbitCameraTest, Reset) {
    OrbitCamera camera;
    
    // Modify camera
    camera.setTarget(glm::vec3(5.0f, 5.0f, 5.0f));
    camera.setDistance(20.0f);
    camera.setAzimuth(180.0f);
    camera.setElevation(-45.0f);
    
    // Reset
    camera.reset();
    
    EXPECT_EQ(camera.getTarget(), glm::vec3(0.0f));
    EXPECT_FLOAT_EQ(camera.getDistance(), 5.0f);
    EXPECT_FLOAT_EQ(camera.getAzimuth(), 0.0f);
    EXPECT_FLOAT_EQ(camera.getElevation(), 30.0f);
}

// --- Test 12: Frame object ---
TEST(OrbitCameraTest, FrameObject) {
    OrbitCamera camera;
    
    glm::vec3 objectCenter(10.0f, 5.0f, -3.0f);
    float objectRadius = 2.0f;
    
    camera.frameObject(objectCenter, objectRadius);
    
    // Target should be at object center
    EXPECT_EQ(camera.getTarget(), objectCenter);
    
    // Distance should be calculated to fit object in view (with margin)
    float expectedDistance = objectRadius / std::tan(glm::radians(45.0f * 0.5f)) * 1.2f;
    EXPECT_NEAR(camera.getDistance(), expectedDistance, 0.01f);
}

// --- Test 13: MVP matrix composition ---
TEST(OrbitCameraTest, MVPComposition) {
    OrbitCamera camera(glm::vec3(0.0f), 10.0f, 45.0f, 30.0f);
    
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = camera.getViewMatrix();
    glm::mat4 projection = camera.getProjectionMatrix(16.0f / 9.0f);
    
    glm::mat4 mvp = projection * view * model;
    
    // MVP should be valid
    float det = glm::determinant(mvp);
    EXPECT_TRUE(std::abs(det) > 0.001f) << "MVP matrix has near-zero determinant";
}

// --- Test 14: Azimuth normalization ---
TEST(OrbitCameraTest, AzimuthNormalization) {
    OrbitCamera camera;
    
    // Azimuth > 360 should normalize
    camera.setAzimuth(450.0f);
    EXPECT_FLOAT_EQ(camera.getAzimuth(), 90.0f);
    
    // Negative azimuth should normalize
    camera.setAzimuth(-90.0f);
    EXPECT_FLOAT_EQ(camera.getAzimuth(), 270.0f);
    
    // Multiple rotations
    camera.setAzimuth(720.0f);
    EXPECT_FLOAT_EQ(camera.getAzimuth(), 0.0f);
}

// --- Test 15: Extreme elevation gimbal lock handling ---
TEST(OrbitCameraTest, GimbalLockHandling) {
    OrbitCamera camera(glm::vec3(0.0f), 5.0f, 0.0f, 88.0f);
    
    // Near vertical view should still produce valid view matrix
    glm::mat4 viewMatrix = camera.getViewMatrix();
    float det = glm::determinant(viewMatrix);
    EXPECT_TRUE(std::abs(det) > 0.1f);
    
    // At max elevation
    camera.setElevation(89.0f);
    viewMatrix = camera.getViewMatrix();
    det = glm::determinant(viewMatrix);
    EXPECT_TRUE(std::abs(det) > 0.1f);
    
    // Rotate azimuth at extreme elevation (test up vector handling)
    camera.rotate(90.0f, 0.0f);
    viewMatrix = camera.getViewMatrix();
    det = glm::determinant(viewMatrix);
    EXPECT_TRUE(std::abs(det) > 0.1f);
}
