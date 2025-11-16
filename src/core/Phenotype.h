/**
 * @file Phenotype.h
 * @brief Classe contenant la géométrie procédurale générée
 * Phase 1.1 - Migration Evo-Devo
 */

#pragma once

#include "core/BasicTypes.h"
#include <vector>
#include <cstdint>

namespace PhenoLab {

/**
 * @brief Représente la géométrie 3D d'une créature générée
 * 
 * Contient tous les vertices, normales, couleurs et indices
 * nécessaires pour le rendu OpenGL.
 */
class Phenotype {
public:
    Phenotype() = default;
    
    /**
     * @brief Ajoute un mesh au phénotype
     * @param vertices Positions des vertices
     * @param normals Normales des vertices
     * @param colors Couleurs des vertices
     * @param indices Indices des triangles (relatifs au mesh ajouté)
     */
    void addMesh(const std::vector<Vec3>& vertices,
                 const std::vector<Vec3>& normals,
                 const std::vector<Color>& colors,
                 const std::vector<uint32_t>& indices);
    
    /**
     * @brief Vide complètement le phénotype
     */
    void clear();
    
    /**
     * @brief Retourne le nombre de vertices
     */
    size_t vertexCount() const { return vertices_.size(); }
    
    /**
     * @brief Retourne le nombre de triangles
     */
    size_t triangleCount() const { return indices_.size() / 3; }
    
    /**
     * @brief Retourne le nombre d'indices
     */
    size_t indexCount() const { return indices_.size(); }
    
    // Accesseurs en lecture seule
    const std::vector<Vec3>& vertices() const { return vertices_; }
    const std::vector<Vec3>& normals() const { return normals_; }
    const std::vector<Color>& colors() const { return colors_; }
    const std::vector<uint32_t>& indices() const { return indices_; }
    
    // Accesseurs en écriture (pour modifications directes si nécessaire)
    std::vector<Vec3>& vertices() { return vertices_; }
    std::vector<Vec3>& normals() { return normals_; }
    std::vector<Color>& colors() { return colors_; }
    std::vector<uint32_t>& indices() { return indices_; }
    
    // Accesseurs pour propriétés matériau (Phase 4.6)
    const std::vector<double>& roughness() const { return roughness_; }
    const std::vector<double>& metallic() const { return metallic_; }
    std::vector<double>& roughness() { return roughness_; }
    std::vector<double>& metallic() { return metallic_; }
    
    // === Evo-Devo metadata (Phase 2.4) ===
    
    /**
     * @brief Structure contenant les métadonnées de développement Evo-Devo
     */
    struct EvoDevoMetadata {
        std::string genomeId;           ///< ID du génome source
        int generation;                  ///< Génération du génome
        std::vector<std::string> parents; ///< IDs des parents
        int finalCellCount;             ///< Nombre final de cellules
        int developmentSteps;            ///< Nombre d'étapes de développement
        float developmentTime;           ///< Temps de développement en secondes
        bool completedSuccessfully;      ///< Développement terminé sans erreur
        std::string errorMessage;        ///< Message d'erreur si échec
        
        EvoDevoMetadata() 
            : generation(0)
            , finalCellCount(0)
            , developmentSteps(0)
            , developmentTime(0.0f)
            , completedSuccessfully(true) {}
    };
    
    // Métadonnées Evo-Devo
    void setEvoDevoMetadata(const EvoDevoMetadata& metadata) { evoDevoMetadata_ = metadata; }
    const EvoDevoMetadata& getEvoDevoMetadata() const { return evoDevoMetadata_; }
    bool hasEvoDevoMetadata() const { return !evoDevoMetadata_.genomeId.empty(); }

private:
    std::vector<Vec3> vertices_;      ///< Positions des vertices
    std::vector<Vec3> normals_;       ///< Normales des vertices
    std::vector<Color> colors_;       ///< Couleurs RGB des vertices
    std::vector<uint32_t> indices_;   ///< Indices des triangles
    
    // Propriétés matériau par vertex (Phase 4.6)
    std::vector<double> roughness_;   ///< Rugosité par vertex [0,1]
    std::vector<double> metallic_;    ///< Métallicité par vertex [0,1]
    
    // Métadonnées Evo-Devo (Phase 2.4)
    EvoDevoMetadata evoDevoMetadata_;
};

} // namespace PhenoLab
