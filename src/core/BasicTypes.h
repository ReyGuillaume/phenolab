/**
 * @file BasicTypes.h
 * @brief Types de base pour PhenoLab (Phase 1.1 - Migration Evo-Devo)
 * 
 * Ce fichier remplace les types extraits de l'ancien GenomeTypes.h
 * Il contient uniquement les structures de base nécessaires au système.
 */

#pragma once

#include <array>
#include <cmath>

namespace PhenoLab {

/**
 * @brief Vecteur 3D simple
 */
struct Vec3 {
    double x, y, z;
    
    Vec3() : x(0.0), y(0.0), z(0.0) {}
    Vec3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
    
    Vec3 operator+(const Vec3& other) const {
        return Vec3(x + other.x, y + other.y, z + other.z);
    }
    
    Vec3 operator-(const Vec3& other) const {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }
    
    Vec3 operator*(double scalar) const {
        return Vec3(x * scalar, y * scalar, z * scalar);
    }
    
    Vec3 operator/(double scalar) const {
        return Vec3(x / scalar, y / scalar, z / scalar);
    }
    
    double dot(const Vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
    
    Vec3 cross(const Vec3& other) const {
        return Vec3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }
    
    double length() const {
        return std::sqrt(x * x + y * y + z * z);
    }
    
    Vec3 normalized() const {
        double len = length();
        if (len > 1e-10) {
            return *this / len;
        }
        return Vec3(0, 0, 0);
    }
};

/**
 * @brief Couleur RGB
 */
struct Color {
    float r, g, b;
    
    Color() : r(1.0f), g(1.0f), b(1.0f) {}
    Color(float r_, float g_, float b_) : r(r_), g(g_), b(b_) {}
};

} // namespace PhenoLab
