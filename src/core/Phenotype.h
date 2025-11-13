#ifndef PHENOLAB_PHENOTYPE_H
#define PHENOLAB_PHENOTYPE_H

#include <vector>

namespace phenolab {

/**
 * @brief Structure représentant un nœud du phénotype 3D
 */
struct PhenotypeNode {
    float position[3] = {0.0f, 0.0f, 0.0f};  // Position 3D (x, y, z)
    float scale[3] = {1.0f, 1.0f, 1.0f};     // Échelle (x, y, z)
    float rotation[4] = {1.0f, 0.0f, 0.0f, 0.0f};  // Quaternion (w, x, y, z)
    float color[3] = {0.5f, 0.8f, 0.5f};     // Couleur RGB [0,1]
    float density = 1.0f;                     // Densité du nœud
    float rigidity = 0.5f;                    // Rigidité [0,1]
    
    /**
     * @brief Constructeur par défaut
     */
    PhenotypeNode() = default;
    
    /**
     * @brief Constructeur avec position
     */
    PhenotypeNode(float x, float y, float z) {
        position[0] = x;
        position[1] = y;
        position[2] = z;
    }
    
    /**
     * @brief Vérifie si le nœud est valide
     */
    bool isValid() const;
};

/**
 * @brief Structure représentant une connexion entre deux nœuds
 */
struct PhenotypeConnection {
    int from = 0;                             // Index du nœud source
    int to = 0;                               // Index du nœud destination
    float weight = 1.0f;                      // Poids de la connexion
    float orientationBias[3] = {0.0f, 1.0f, 0.0f};  // Biais d'orientation (direction préférentielle)
    
    /**
     * @brief Constructeur par défaut
     */
    PhenotypeConnection() = default;
    
    /**
     * @brief Constructeur avec indices
     */
    PhenotypeConnection(int fromIdx, int toIdx) : from(fromIdx), to(toIdx) {}
    
    /**
     * @brief Vérifie si la connexion est valide
     */
    bool isValid(int nodeCount) const;
};

/**
 * @brief Phénotype complet représentant un organisme 3D
 */
class Phenotype {
public:
    std::vector<PhenotypeNode> nodes;              // Liste des nœuds
    std::vector<PhenotypeConnection> connections;  // Liste des connexions
    
    /**
     * @brief Constructeur par défaut
     */
    Phenotype();
    
    /**
     * @brief Ajoute un nœud au phénotype
     */
    void addNode(const PhenotypeNode &node) {
        nodes.push_back(node);
    }
    
    /**
     * @brief Ajoute une connexion au phénotype
     */
    void addConnection(const PhenotypeConnection &connection) {
        connections.push_back(connection);
    }
    
    /**
     * @brief Vérifie si le phénotype est valide
     */
    bool isValid() const;
    
    /**
     * @brief Retourne le nombre de nœuds
     */
    size_t getNodeCount() const { return nodes.size(); }
    
    /**
     * @brief Retourne le nombre de connexions
     */
    size_t getConnectionCount() const { return connections.size(); }
    
    /**
     * @brief Efface tous les nœuds et connexions
     */
    void clear() {
        nodes.clear();
        connections.clear();
    }
};

} // namespace phenolab

#endif // PHENOLAB_PHENOTYPE_H
