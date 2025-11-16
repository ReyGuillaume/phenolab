/**
 * @file MeshGenerator.h
 * @brief Génère un mesh 3D à partir d'un embryon développé (Phase 2.4)
 * 
 * Convertit un embryon (collection de cellules) en Phenotype (géométrie 3D)
 * en utilisant différents algorithmes de skinning (metaballs, convex hull, etc.)
 */

#pragma once

#include "../core/Phenotype.h"
#include "../core/evo/Embryo.h"
#include "../core/evo/GenomeEvo.h"
#include <memory>
#include <vector>
#include <map>

namespace phenolab {

/**
 * @brief Générateur de mesh à partir d'un embryon
 * 
 * Convertit la structure cellulaire d'un embryon en géométrie 3D
 * pour le rendu. Supporte plusieurs algorithmes de génération.
 */
class MeshGenerator {
public:
    MeshGenerator() = default;
    
    /**
     * @brief Génère un Phenotype à partir d'un embryon développé
     * 
     * @param embryo L'embryon source contenant les cellules
     * @param genome Le génome définissant les paramètres de rendu
     * @return Un Phenotype prêt pour le rendu
     */
    static PhenoLab::Phenotype generateFromEmbryo(
        const Embryo& embryo,
        const GenomeEvo& genome
    );
    
private:
    // === Algorithmes de skinning ===
    
    /**
     * @brief Génère un mesh par metaballs/marching cubes
     * Crée une surface organique fluide autour des cellules
     */
    static PhenoLab::Phenotype generateWithMetaballs(
        const Embryo& embryo,
        const GenomeEvo& genome
    );
    
    /**
     * @brief Génère un mesh par enveloppe convexe
     * Plus rapide mais moins organique
     */
    static PhenoLab::Phenotype generateWithConvexHull(
        const Embryo& embryo,
        const GenomeEvo& genome
    );
    
    // === Helpers pour métaballs ===
    
    /**
     * @brief Structure représentant un cube dans la grille de marching cubes
     */
    struct GridCube {
        Vec3 corners[8];      // Positions des 8 coins
        float values[8];      // Valeurs du champ aux coins
    };
    
    /**
     * @brief Calcule la valeur du champ métaball à une position donnée
     * 
     * @param position Position où évaluer le champ
     * @param cells Liste des cellules contribuant au champ
     * @param radius Rayon d'influence de chaque cellule
     * @return Valeur du champ (0 = loin, 1+ = proche d'une cellule)
     */
    static float evaluateMetaballField(
        const Vec3& position,
        const std::vector<std::shared_ptr<Cell>>& cells,
        float radius
    );
    
    /**
     * @brief Effectue le marching cubes sur un cube de la grille
     * 
     * @param cube Le cube à traiter
     * @param threshold Seuil d'isosurface (typiquement 0.5)
     * @param vertices Output: vertices générés
     * @param indices Output: indices des triangles
     */
    static void marchCube(
        const GridCube& cube,
        float threshold,
        std::vector<PhenoLab::Vec3>& vertices,
        std::vector<uint32_t>& indices
    );
    
    /**
     * @brief Calcule la bounding box de toutes les cellules
     */
    static void computeBoundingBox(
        const std::vector<std::shared_ptr<Cell>>& cells,
        Vec3& minBounds,
        Vec3& maxBounds
    );
    
    // === Helpers pour couleurs et matériaux ===
    
    /**
     * @brief Obtient la couleur d'un type de cellule depuis le génome
     * 
     * @param cellType Type de cellule (ex: "stem", "fin_cell")
     * @param genome Génome contenant les règles de rendu
     * @return Couleur RGB
     */
    static PhenoLab::Color getCellColor(
        const std::string& cellType,
        const GenomeEvo& genome
    );
    
    /**
     * @brief Calcule la couleur interpolée à une position donnée
     * Basé sur les cellules proches et leurs types
     * 
     * @param position Position où calculer la couleur
     * @param cells Liste des cellules
     * @param genome Génome pour les règles de couleur
     * @param influenceRadius Rayon d'influence pour l'interpolation
     * @return Couleur interpolée
     */
    static PhenoLab::Color interpolateColor(
        const Vec3& position,
        const std::vector<std::shared_ptr<Cell>>& cells,
        const GenomeEvo& genome,
        float influenceRadius
    );
    
    // === Helpers pour normales ===
    
    /**
     * @brief Calcule les normales des vertices par interpolation
     * 
     * @param vertices Liste des vertices
     * @param indices Liste des indices
     * @return Vecteur de normales (une par vertex)
     */
    static std::vector<PhenoLab::Vec3> computeNormals(
        const std::vector<PhenoLab::Vec3>& vertices,
        const std::vector<uint32_t>& indices
    );
    
    /**
     * @brief Calcule la normale d'un triangle
     */
    static PhenoLab::Vec3 computeTriangleNormal(
        const PhenoLab::Vec3& v0,
        const PhenoLab::Vec3& v1,
        const PhenoLab::Vec3& v2
    );
    
    // === Helpers pour optimisation ===
    
    /**
     * @brief Supprime les vertices dupliqués
     * 
     * @param vertices Liste des vertices (sera modifiée)
     * @param normals Liste des normales (sera modifiée)
     * @param colors Liste des couleurs (sera modifiée)
     * @param indices Liste des indices (sera mise à jour)
     */
    static void removeDuplicateVertices(
        std::vector<PhenoLab::Vec3>& vertices,
        std::vector<PhenoLab::Vec3>& normals,
        std::vector<PhenoLab::Color>& colors,
        std::vector<uint32_t>& indices
    );
    
    /**
     * @brief Simplifie le mesh en fusionnant triangles coplanaires
     */
    static void simplifyMesh(
        std::vector<PhenoLab::Vec3>& vertices,
        std::vector<uint32_t>& indices,
        float threshold = 0.01f
    );
    
    // === Marching cubes lookup tables ===
    static const int edgeTable[256];
    static const int triTable[256][16];
    
    // === Helpers mathématiques ===
    static float length(const Vec3& v);
    static Vec3 normalize(const Vec3& v);
    static float dot(const Vec3& a, const Vec3& b);
    static Vec3 cross(const Vec3& a, const Vec3& b);
    static Vec3 lerp(const Vec3& a, const Vec3& b, float t);
};

} // namespace phenolab
