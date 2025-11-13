// SimpleDeveloper.cpp - Implementation Phase 2.1
#include "developer/SimpleDeveloper.h"
#include <cmath>

namespace phenolab {

float SimpleDeveloper::getGeneValue(const Genome &genome, const std::string &name, float defaultValue) const {
    if (genome.genes.count(name) > 0) {
        return genome.genes.at(name).value;
    }
    return defaultValue;
}

Phenotype SimpleDeveloper::develop(const Genome &genome, std::mt19937 &rng) const {
    Phenotype phenotype;
    
    // Extraire les paramètres du génome
    float growthBias = getGeneValue(genome, "growth_bias", 0.5f);
    float branchingIntensity = getGeneValue(genome, "branching_intensity", 0.2f);
    float symmetryFactor = getGeneValue(genome, "symmetry_factor", 0.8f);
    float baseSize = getGeneValue(genome, "base_size", 0.1f);
    float pigmentRed = getGeneValue(genome, "pigment_red", 0.5f);
    float pigmentGreen = getGeneValue(genome, "pigment_green", 0.8f);
    float pigmentBlue = getGeneValue(genome, "pigment_blue", 0.5f);
    
    // Créer le nœud racine
    PhenotypeNode root;
    root.position[0] = 0.0f;
    root.position[1] = 0.0f;
    root.position[2] = 0.0f;
    root.scale[0] = baseSize;
    root.scale[1] = baseSize;
    root.scale[2] = baseSize;
    root.color[0] = pigmentRed;
    root.color[1] = pigmentGreen;
    root.color[2] = pigmentBlue;
    phenotype.addNode(root);
    
    // Calculer la profondeur maximale basée sur growth_bias
    int maxDepth = static_cast<int>(3.0f + growthBias * 5.0f);
    
    // Calculer le nombre de branches basées sur branching_intensity
    int numBranches = static_cast<int>(1.0f + branchingIntensity * 4.0f);
    
    // Direction initiale (vers le haut)
    float direction[3] = {0.0f, 1.0f, 0.0f};
    
    // Faire croître les branches principales
    for (int i = 0; i < numBranches; ++i) {
        float angle = (2.0f * 3.14159f * i) / numBranches;
        float branchDir[3] = {
            std::sin(angle) * (1.0f - symmetryFactor),
            growthBias,
            std::cos(angle) * (1.0f - symmetryFactor)
        };
        
        // Normaliser la direction
        float len = std::sqrt(branchDir[0] * branchDir[0] + 
                             branchDir[1] * branchDir[1] + 
                             branchDir[2] * branchDir[2]);
        if (len > 0.001f) {
            branchDir[0] /= len;
            branchDir[1] /= len;
            branchDir[2] /= len;
        }
        
        float startPos[3] = {0.0f, baseSize, 0.0f};
        growBranch(phenotype, 0, startPos, branchDir, 1, maxDepth, genome, rng);
    }
    
    return phenotype;
}

void SimpleDeveloper::growBranch(Phenotype &phenotype, int parentIdx,
                                 float position[3], float direction[3],
                                 int depth, int maxDepth,
                                 const Genome &genome, std::mt19937 &rng) const {
    if (depth > maxDepth) return;
    
    // Extraire les paramètres
    float branchingAngle = getGeneValue(genome, "branching_angle_mean", 0.3f);
    float tapering = getGeneValue(genome, "tapering", 0.5f);
    float curvature = getGeneValue(genome, "curvature_local", 0.1f);
    float baseSize = getGeneValue(genome, "base_size", 0.1f);
    float pigmentRed = getGeneValue(genome, "pigment_red", 0.5f);
    float pigmentGreen = getGeneValue(genome, "pigment_green", 0.8f);
    float pigmentBlue = getGeneValue(genome, "pigment_blue", 0.5f);
    
    // Calculer la taille du nœud avec tapering
    float sizeFactor = 1.0f - (tapering * depth / maxDepth);
    float nodeSize = baseSize * sizeFactor;
    
    // Longueur du segment
    float segmentLength = baseSize * 2.0f;
    
    // Calculer la nouvelle position
    float newPos[3];
    newPos[0] = position[0] + direction[0] * segmentLength;
    newPos[1] = position[1] + direction[1] * segmentLength;
    newPos[2] = position[2] + direction[2] * segmentLength;
    
    // Créer le nouveau nœud
    PhenotypeNode node;
    node.position[0] = newPos[0];
    node.position[1] = newPos[1];
    node.position[2] = newPos[2];
    node.scale[0] = nodeSize;
    node.scale[1] = nodeSize;
    node.scale[2] = nodeSize;
    
    // Variation de couleur avec la profondeur
    float colorVariation = depth / (float)maxDepth * 0.2f;
    node.color[0] = std::min(1.0f, pigmentRed + colorVariation);
    node.color[1] = std::min(1.0f, pigmentGreen - colorVariation * 0.5f);
    node.color[2] = std::min(1.0f, pigmentBlue + colorVariation * 0.3f);
    
    int nodeIdx = static_cast<int>(phenotype.nodes.size());
    phenotype.addNode(node);
    
    // Créer la connexion
    PhenotypeConnection conn(parentIdx, nodeIdx);
    conn.weight = sizeFactor;
    conn.orientationBias[0] = direction[0];
    conn.orientationBias[1] = direction[1];
    conn.orientationBias[2] = direction[2];
    phenotype.addConnection(conn);
    
    // Continuer la croissance ou brancher
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    float branchingProb = branchingAngle * (1.0f - depth / (float)maxDepth);
    
    if (dist(rng) < branchingProb && depth < maxDepth - 1) {
        // Créer 2 branches
        for (int i = 0; i < 2; ++i) {
            float angle = (i == 0 ? 1.0f : -1.0f) * branchingAngle * 3.14159f;
            float newDir[3] = {
                direction[0] + std::sin(angle) * curvature,
                direction[1],
                direction[2] + std::cos(angle) * curvature
            };
            
            // Normaliser
            float len = std::sqrt(newDir[0] * newDir[0] + 
                                 newDir[1] * newDir[1] + 
                                 newDir[2] * newDir[2]);
            if (len > 0.001f) {
                newDir[0] /= len;
                newDir[1] /= len;
                newDir[2] /= len;
            }
            
            growBranch(phenotype, nodeIdx, newPos, newDir, depth + 1, maxDepth, genome, rng);
        }
    } else {
        // Continuer en ligne droite avec légère courbure
        float newDir[3] = {
            direction[0] + (dist(rng) - 0.5f) * curvature,
            direction[1],
            direction[2] + (dist(rng) - 0.5f) * curvature
        };
        
        // Normaliser
        float len = std::sqrt(newDir[0] * newDir[0] + 
                             newDir[1] * newDir[1] + 
                             newDir[2] * newDir[2]);
        if (len > 0.001f) {
            newDir[0] /= len;
            newDir[1] /= len;
            newDir[2] /= len;
        }
        
        growBranch(phenotype, nodeIdx, newPos, newDir, depth + 1, maxDepth, genome, rng);
    }
}

} // namespace phenolab
