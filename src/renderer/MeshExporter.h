// MeshExporter.h - Phase 2.3 Mesh export utilities
#ifndef PHENOLAB_MESH_EXPORTER_H
#define PHENOLAB_MESH_EXPORTER_H

#include "core/Phenotype.h"
#include <string>
#include <vector>

namespace phenolab {

/**
 * @brief Structure représentant un mesh triangulaire
 */
struct Mesh {
    std::vector<float> vertices;   // x,y,z triplets
    std::vector<float> normals;    // nx,ny,nz triplets
    std::vector<float> colors;     // r,g,b triplets
    std::vector<unsigned int> indices;  // Triangle indices (3 per triangle)
    
    /**
     * @brief Vérifie si le mesh est valide
     */
    bool isValid() const;
    
    /**
     * @brief Retourne le nombre de vertices
     */
    size_t getVertexCount() const { return vertices.size() / 3; }
    
    /**
     * @brief Retourne le nombre de triangles
     */
    size_t getTriangleCount() const { return indices.size() / 3; }
};

/**
 * @brief Classe pour exporter des phénotypes en meshes 3D
 */
class MeshExporter {
public:
    /**
     * @brief Constructeur par défaut
     */
    MeshExporter();
    
    /**
     * @brief Génère un mesh à partir d'un phénotype
     * 
     * Chaque nœud du phénotype est converti en une sphère ou cylindre.
     * Les connexions sont représentées par des cylindres entre nœuds.
     * 
     * @param phenotype Le phénotype source
     * @return Le mesh généré
     */
    Mesh generateMesh(const Phenotype &phenotype) const;
    
    /**
     * @brief Exporte un mesh au format OBJ
     * 
     * @param mesh Le mesh à exporter
     * @param filename Chemin du fichier OBJ
     * @return true si l'export a réussi
     */
    bool exportToOBJ(const Mesh &mesh, const std::string &filename) const;
    
    /**
     * @brief Génère et exporte un phénotype directement en OBJ
     * 
     * @param phenotype Le phénotype source
     * @param filename Chemin du fichier OBJ
     * @return true si l'export a réussi
     */
    bool exportPhenotypeToOBJ(const Phenotype &phenotype, const std::string &filename) const;
    
    /**
     * @brief Configure la résolution des sphères/cylindres
     * 
     * @param segments Nombre de segments (défaut: 8)
     */
    void setResolution(int segments) { resolution_ = segments; }

private:
    /**
     * @brief Génère une sphère UV
     * 
     * @param center Centre de la sphère
     * @param radius Rayon
     * @param color Couleur RGB
     * @param mesh Mesh à remplir
     */
    void generateSphere(const float center[3], float radius, const float color[3], Mesh &mesh) const;
    
    /**
     * @brief Génère un cylindre entre deux points
     * 
     * @param start Point de départ
     * @param end Point d'arrivée
     * @param radius Rayon
     * @param color Couleur RGB
     * @param mesh Mesh à remplir
     */
    void generateCylinder(const float start[3], const float end[3], 
                         float radius, const float color[3], Mesh &mesh) const;
    
    /**
     * @brief Normalise un vecteur
     */
    void normalize(float vec[3]) const;
    
    /**
     * @brief Produit vectoriel
     */
    void cross(const float a[3], const float b[3], float result[3]) const;
    
    int resolution_ = 8;  // Résolution des primitives (segments)
};

} // namespace phenolab

#endif // PHENOLAB_MESH_EXPORTER_H
