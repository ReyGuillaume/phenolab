// Phenotype.cpp - Implementation Phase 2.1
#include "core/Phenotype.h"
#include <cmath>
#include <limits>

namespace phenolab {

Phenotype::Phenotype() {
    // Constructeur par défaut
}

bool PhenotypeNode::isValid() const {
    // Vérifier que les positions sont finies
    for (int i = 0; i < 3; ++i) {
        if (!std::isfinite(position[i])) return false;
        if (!std::isfinite(scale[i])) return false;
        if (scale[i] <= 0.0f) return false; // Échelles doivent être positives
    }
    
    // Vérifier que les couleurs sont dans [0,1]
    for (int i = 0; i < 3; ++i) {
        if (color[i] < 0.0f || color[i] > 1.0f) return false;
    }
    
    // Vérifier le quaternion
    for (int i = 0; i < 4; ++i) {
        if (!std::isfinite(rotation[i])) return false;
    }
    
    // Vérifier density et rigidity
    if (!std::isfinite(density) || density < 0.0f) return false;
    if (!std::isfinite(rigidity) || rigidity < 0.0f || rigidity > 1.0f) return false;
    
    return true;
}

bool PhenotypeConnection::isValid(int nodeCount) const {
    // Vérifier que les indices sont valides
    if (from < 0 || from >= nodeCount) return false;
    if (to < 0 || to >= nodeCount) return false;
    if (from == to) return false; // Pas de self-loop
    
    // Vérifier le poids
    if (!std::isfinite(weight) || weight < 0.0f) return false;
    
    // Vérifier orientationBias
    for (int i = 0; i < 3; ++i) {
        if (!std::isfinite(orientationBias[i])) return false;
    }
    
    return true;
}

bool Phenotype::isValid() const {
    // Vérifier qu'il y a au moins un nœud
    if (nodes.empty()) return false;
    
    // Vérifier chaque nœud
    for (const auto &node : nodes) {
        if (!node.isValid()) return false;
    }
    
    // Vérifier chaque connexion
    int nodeCount = static_cast<int>(nodes.size());
    for (const auto &conn : connections) {
        if (!conn.isValid(nodeCount)) return false;
    }
    
    return true;
}

} // namespace phenolab
