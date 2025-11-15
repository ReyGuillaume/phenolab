/**
 * @file Phenotype.cpp
 * @brief Implémentation de la classe Phenotype (Phase 4.1)
 */

#include "core/Phenotype.h"

namespace PhenoLab {

void Phenotype::addMesh(const std::vector<Vec3>& vertices,
                        const std::vector<Vec3>& normals,
                        const std::vector<Color>& colors,
                        const std::vector<uint32_t>& indices) {
    // Offset pour les indices (basé sur le nombre actuel de vertices)
    uint32_t indexOffset = static_cast<uint32_t>(vertices_.size());
    
    // Ajouter les vertices
    vertices_.insert(vertices_.end(), vertices.begin(), vertices.end());
    
    // Ajouter les normales
    normals_.insert(normals_.end(), normals.begin(), normals.end());
    
    // Ajouter les couleurs
    colors_.insert(colors_.end(), colors.begin(), colors.end());
    
    // Ajouter les indices avec offset
    for (uint32_t index : indices) {
        indices_.push_back(index + indexOffset);
    }
}

void Phenotype::clear() {
    vertices_.clear();
    normals_.clear();
    colors_.clear();
    indices_.clear();
    roughness_.clear();
    metallic_.clear();
}

} // namespace PhenoLab
