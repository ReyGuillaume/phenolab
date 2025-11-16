#pragma once

#include "renderer/GLMesh.h"
#include "core/Phenotype.h"
#include <iostream>
#include <cmath>
#include <limits>

// Forward declaration du namespace PhenoLab
namespace PhenoLab {
    class Phenotype;
}

namespace phenolab {

/**
 * @brief Structure représentant une bounding box (AABB)
 */
struct BoundingBox {
    float minX, minY, minZ;
    float maxX, maxY, maxZ;

    BoundingBox()
        : minX(std::numeric_limits<float>::max())
        , minY(std::numeric_limits<float>::max())
        , minZ(std::numeric_limits<float>::max())
        , maxX(std::numeric_limits<float>::lowest())
        , maxY(std::numeric_limits<float>::lowest())
        , maxZ(std::numeric_limits<float>::lowest())
    {}

    /**
     * @brief Étend la bounding box pour inclure un point
     */
    void extend(float x, float y, float z) {
        minX = std::min(minX, x);
        minY = std::min(minY, y);
        minZ = std::min(minZ, z);
        maxX = std::max(maxX, x);
        maxY = std::max(maxY, y);
        maxZ = std::max(maxZ, z);
    }

    /**
     * @brief Calcule le centre de la bounding box
     */
    void getCenter(float& x, float& y, float& z) const {
        x = (minX + maxX) * 0.5f;
        y = (minY + maxY) * 0.5f;
        z = (minZ + maxZ) * 0.5f;
    }

    /**
     * @brief Calcule le rayon (distance du centre au coin le plus éloigné)
     */
    float getRadius() const {
        float cx, cy, cz;
        getCenter(cx, cy, cz);
        float dx = maxX - cx;
        float dy = maxY - cy;
        float dz = maxZ - cz;
        return std::sqrt(dx*dx + dy*dy + dz*dz);
    }

    /**
     * @brief Vérifie si la bounding box est valide (contient au moins un point)
     */
    bool isValid() const {
        return minX <= maxX && minY <= maxY && minZ <= maxZ;
    }
};

/**
 * @brief Classe utilitaire pour convertir Phenotype en GLMesh
 * 
 * Responsabilités :
 * - Convertir les données du Phenotype (Vec3, Color) en format Vertex pour GLMesh
 * - Valider la cohérence des données (indices dans bounds, normales normalisées)
 * - Calculer bounding box pour culling/camera positioning
 * - Logger statistiques du mesh (nb vertices, triangles, size mémoire)
 */
class MeshBuilder {
public:
    /**
     * @brief Construit un GLMesh depuis un Phenotype
     * 
     * Convertit les données séparées du Phenotype (vertices, normals, colors, etc.)
     * en format interleaved pour GLMesh. Effectue validation et calcul de bounding box.
     * 
     * @param phenotype Le phénotype source avec géométrie générée
     * @return GLMesh prêt à être uploadé et rendu
     * @throws std::runtime_error si données invalides (indices out of bounds, normales NaN, etc.)
     */
    static GLMesh buildFromPhenotype(const PhenoLab::Phenotype& phenotype);

    /**
     * @brief Convertit Phenotype en données Vertex brutes (sans upload OpenGL)
     * 
     * Utile pour éviter upload OpenGL dans mauvais contexte.
     * 
     * @param phenotype Le phénotype source
     * @param outVertices Vector de vertices interleaved (output)
     * @param outIndices Vector d'indices (output)
     */
    static void convertPhenotypeToVertices(const PhenoLab::Phenotype& phenotype,
                                            std::vector<Vertex>& outVertices,
                                            std::vector<uint32_t>& outIndices);

    /**
     * @brief Calcule la bounding box d'un phenotype
     * 
     * @param phenotype Le phénotype à analyser
     * @return BoundingBox englobant tous les vertices
     */
    static BoundingBox calculateBoundingBox(const PhenoLab::Phenotype& phenotype);

    /**
     * @brief Valide la cohérence des données du phenotype
     * 
     * Vérifie :
     * - Indices dans bounds [0, vertexCount)
     * - Normales normalisées (longueur ~1.0)
     * - Pas de NaN dans vertices/normals/colors
     * - Couleurs dans range [0,1]
     * - Material properties dans range [0,1]
     * 
     * @param phenotype Le phénotype à valider
     * @return true si toutes les validations passent
     * @throws std::runtime_error si validation échoue avec message détaillé
     */
    static bool validate(const PhenoLab::Phenotype& phenotype);

private:
    /**
     * @brief Vérifie qu'une normale est normalisée (longueur ~1.0)
     * 
     * @param nx, ny, nz Composantes de la normale
     * @param tolerance Tolérance pour la longueur (défaut: 0.01)
     * @return true si longueur dans [1-tol, 1+tol]
     */
    static bool isNormalValid(double nx, double ny, double nz, double tolerance = 0.01);

    /**
     * @brief Vérifie qu'une valeur n'est pas NaN ou infinie
     */
    static bool isFinite(double value);

    /**
     * @brief Logger les statistiques du mesh
     */
    static void logStatistics(size_t vertexCount, size_t indexCount, const BoundingBox& bbox);
};

} // namespace phenolab
