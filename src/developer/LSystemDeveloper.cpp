// LSystemDeveloper.cpp - Phase 2.2 Implementation
#include "developer/LSystemDeveloper.h"
#include <cmath>
#include <stack>
#include <random>

namespace phenolab {

LSystemDeveloper::LSystemDeveloper() = default;

float LSystemDeveloper::getGeneValue(const Genome &genome, const std::string &name, float defaultValue) const {
    if (genome.genes.count(name) > 0) {
        return genome.genes.at(name).value;
    }
    return defaultValue;
}

void LSystemDeveloper::initializeRules(const Genome &genome, 
                                       std::unordered_map<char, std::string> &rules) const {
    // Extraire les paramètres du génome
    float branchingIntensity = getGeneValue(genome, "branching_intensity", 0.3f);
    float symmetryFactor = getGeneValue(genome, "symmetry_factor", 0.8f);
    
    // Règles basées sur le génome
    // Plus branching_intensity est élevé, plus on a de branches
    if (branchingIntensity < 0.3f) {
        // Croissance simple, peu de branches
        rules['F'] = "FF";
        rules['X'] = "F[+X][-X]FX";
    } else if (branchingIntensity < 0.6f) {
        // Croissance modérée
        rules['F'] = "FF+[+F-F-F]-[-F+F+F]";
        rules['X'] = "F[+X]F[-X]+X";
    } else {
        // Croissance dense
        rules['F'] = "FF";
        rules['X'] = "F-[[X]+X]+F[+FX]-X";
    }
    
    // Symétrie influence les règles
    if (symmetryFactor > 0.7f) {
        // Ajuster pour plus de symétrie
        rules['F'] = "F[+F]F[-F]F";
    }
}

std::string LSystemDeveloper::expandLSystem(const std::string &axiom,
                                           const std::unordered_map<char, std::string> &rules,
                                           int iterations) const {
    std::string current = axiom;
    
    for (int i = 0; i < iterations; ++i) {
        std::string next;
        next.reserve(current.size() * 2); // Préallocation
        
        for (char c : current) {
            auto it = rules.find(c);
            if (it != rules.end()) {
                next += it->second;
            } else {
                next += c;
            }
        }
        
        current = std::move(next);
        
        // Limiter la taille pour éviter explosion
        if (current.size() > 100000) {
            break;
        }
    }
    
    return current;
}

void LSystemDeveloper::rotateVector(float vec[3], const float axis[3], float angle) const {
    // Rotation avec formule de Rodrigues
    float cosA = std::cos(angle);
    float sinA = std::sin(angle);
    float oneMinusCosA = 1.0f - cosA;
    
    // Normaliser l'axe
    float axisLen = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    if (axisLen < 0.001f) return;
    
    float axisNorm[3] = {axis[0] / axisLen, axis[1] / axisLen, axis[2] / axisLen};
    
    // Produit scalaire
    float dot = vec[0] * axisNorm[0] + vec[1] * axisNorm[1] + vec[2] * axisNorm[2];
    
    // Produit vectoriel
    float cross[3] = {
        axisNorm[1] * vec[2] - axisNorm[2] * vec[1],
        axisNorm[2] * vec[0] - axisNorm[0] * vec[2],
        axisNorm[0] * vec[1] - axisNorm[1] * vec[0]
    };
    
    // Formule de Rodrigues
    vec[0] = vec[0] * cosA + cross[0] * sinA + axisNorm[0] * dot * oneMinusCosA;
    vec[1] = vec[1] * cosA + cross[1] * sinA + axisNorm[1] * dot * oneMinusCosA;
    vec[2] = vec[2] * cosA + cross[2] * sinA + axisNorm[2] * dot * oneMinusCosA;
}

void LSystemDeveloper::interpretLString(const std::string &lstring,
                                       Phenotype &phenotype,
                                       const Genome &genome,
                                       std::mt19937 &rng) const {
    // Extraire les paramètres
    float branchingAngle = getGeneValue(genome, "branching_angle_mean", 0.4f) * 3.14159f;
    float baseSize = getGeneValue(genome, "base_size", 0.1f);
    float tapering = getGeneValue(genome, "tapering", 0.5f);
    float curvature = getGeneValue(genome, "curvature_local", 0.1f);
    float pigmentRed = getGeneValue(genome, "pigment_red", 0.5f);
    float pigmentGreen = getGeneValue(genome, "pigment_green", 0.8f);
    float pigmentBlue = getGeneValue(genome, "pigment_blue", 0.5f);
    
    // État initial de la turtle
    TurtleState state;
    state.position[0] = 0.0f;
    state.position[1] = 0.0f;
    state.position[2] = 0.0f;
    state.direction[0] = 0.0f;
    state.direction[1] = 1.0f;
    state.direction[2] = 0.0f;
    state.up[0] = 0.0f;
    state.up[1] = 0.0f;
    state.up[2] = 1.0f;
    state.scale = baseSize;
    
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
    state.nodeIndex = 0;
    
    std::stack<TurtleState> stateStack;
    std::uniform_real_distribution<float> dist(-curvature, curvature);
    
    int nodeCount = 1;
    float segmentLength = baseSize * 2.0f;
    
    // Interpréter la chaîne
    for (char c : lstring) {
        if (nodeCount > 5000) break; // Limiter la complexité
        
        switch (c) {
            case 'F': {
                // Avancer et créer un segment
                float newPos[3] = {
                    state.position[0] + state.direction[0] * segmentLength,
                    state.position[1] + state.direction[1] * segmentLength,
                    state.position[2] + state.direction[2] * segmentLength
                };
                
                // Appliquer tapering
                state.scale *= (1.0f - tapering * 0.1f);
                if (state.scale < baseSize * 0.1f) state.scale = baseSize * 0.1f;
                
                // Créer nouveau nœud
                PhenotypeNode node;
                node.position[0] = newPos[0];
                node.position[1] = newPos[1];
                node.position[2] = newPos[2];
                node.scale[0] = state.scale;
                node.scale[1] = state.scale;
                node.scale[2] = state.scale;
                
                // Variation de couleur
                float depth = nodeCount / 50.0f;
                node.color[0] = std::min(1.0f, pigmentRed + depth * 0.1f);
                node.color[1] = std::max(0.0f, pigmentGreen - depth * 0.1f);
                node.color[2] = std::min(1.0f, pigmentBlue + depth * 0.05f);
                
                int newNodeIdx = static_cast<int>(phenotype.nodes.size());
                phenotype.addNode(node);
                
                // Créer connexion
                PhenotypeConnection conn(state.nodeIndex, newNodeIdx);
                conn.weight = state.scale / baseSize;
                conn.orientationBias[0] = state.direction[0];
                conn.orientationBias[1] = state.direction[1];
                conn.orientationBias[2] = state.direction[2];
                phenotype.addConnection(conn);
                
                // Mettre à jour l'état
                state.position[0] = newPos[0];
                state.position[1] = newPos[1];
                state.position[2] = newPos[2];
                state.nodeIndex = newNodeIdx;
                
                nodeCount++;
                break;
            }
            
            case '+': {
                // Tourner à gauche autour de l'axe up
                rotateVector(state.direction, state.up, branchingAngle + dist(rng));
                break;
            }
            
            case '-': {
                // Tourner à droite autour de l'axe up
                rotateVector(state.direction, state.up, -branchingAngle + dist(rng));
                break;
            }
            
            case '[': {
                // Sauvegarder l'état
                stateStack.push(state);
                break;
            }
            
            case ']': {
                // Restaurer l'état
                if (!stateStack.empty()) {
                    state = stateStack.top();
                    stateStack.pop();
                }
                break;
            }
            
            case 'X': {
                // Symbole non-terminal, ignoré dans l'interprétation
                break;
            }
            
            default:
                // Ignorer les autres symboles
                break;
        }
    }
}

Phenotype LSystemDeveloper::develop(const Genome &genome, std::mt19937 &rng) const {
    Phenotype phenotype;
    
    // Initialiser les règles basées sur le génome
    std::unordered_map<char, std::string> rules;
    initializeRules(genome, rules);
    
    // Paramètres L-System
    std::string axiom = "X";
    float growthBias = getGeneValue(genome, "growth_bias", 0.5f);
    int iterations = static_cast<int>(2.0f + growthBias * 3.0f); // 2-5 itérations
    
    // Expander le L-System
    std::string lstring = expandLSystem(axiom, rules, iterations);
    
    // Interpréter la chaîne pour créer le phénotype
    interpretLString(lstring, phenotype, genome, rng);
    
    return phenotype;
}

} // namespace phenolab
