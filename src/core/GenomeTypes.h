/**
 * @file GenomeTypes.h
 * @brief Types de base pour le Genome V7 (Phase 3.1)
 * 
 * Définit Vec3, Color et opérateurs mathématiques avec serialization JSON.
 */

#pragma once

#include <nlohmann/json.hpp>
#include <cmath>

namespace PhenoLab {

using json = nlohmann::json;

/**
 * @brief Vecteur 3D pour positions, orientations, couleurs
 */
struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    // Constructeurs
    Vec3() = default;
    Vec3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}

    // Opérateurs mathématiques
    Vec3 operator+(const Vec3& other) const {
        return Vec3(x + other.x, y + other.y, z + other.z);
    }

    Vec3 operator-(const Vec3& other) const {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator*(double scalar) const {
        return Vec3(x * scalar, y * scalar, z * scalar);
    }

    Vec3 operator/(double scalar) const {
        return Vec3(x / scalar, y / scalar, z / scalar);
    }

    Vec3& operator+=(const Vec3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    Vec3& operator-=(const Vec3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    Vec3& operator*=(double scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }

    // Produit scalaire (dot product)
    double dot(const Vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    // Norme (longueur)
    double length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    // Norme au carré (évite sqrt)
    double lengthSquared() const {
        return x * x + y * y + z * z;
    }

    // Normalisation
    Vec3 normalized() const {
        double len = length();
        if (len < 1e-10) {
            return Vec3(0, 0, 0);
        }
        return Vec3(x / len, y / len, z / len);
    }

    // Normalisation in-place
    void normalize() {
        double len = length();
        if (len > 1e-10) {
            x /= len;
            y /= len;
            z /= len;
        }
    }

    // Produit vectoriel (cross product)
    Vec3 cross(const Vec3& other) const {
        return Vec3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }

    // Comparaison
    bool operator==(const Vec3& other) const {
        return std::abs(x - other.x) < 1e-10 &&
               std::abs(y - other.y) < 1e-10 &&
               std::abs(z - other.z) < 1e-10;
    }

    bool operator!=(const Vec3& other) const {
        return !(*this == other);
    }
};

// Opérateur scalar * Vec3
inline Vec3 operator*(double scalar, const Vec3& v) {
    return v * scalar;
}

/**
 * @brief Alias pour couleurs RGB dans [0,1]
 */
using Color = Vec3;

// Serialization JSON pour Vec3
inline void to_json(json& j, const Vec3& v) {
    j = json::array({v.x, v.y, v.z});
}

inline void from_json(const json& j, Vec3& v) {
    if (j.is_array() && j.size() >= 3) {
        v.x = j[0].get<double>();
        v.y = j[1].get<double>();
        v.z = j[2].get<double>();
    } else {
        v = Vec3(0, 0, 0);
    }
}

} // namespace PhenoLab
