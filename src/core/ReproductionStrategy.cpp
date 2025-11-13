// ReproductionStrategy.cpp - Phase 3.1 Implementation
#include "core/ReproductionStrategy.h"
#include <algorithm>
#include <vector>
#include <unordered_set>

namespace phenolab {

ReproductionStrategy::ReproductionStrategy(const ReproductionParams &params)
    : params_(params) {}

void ReproductionStrategy::applyMutation(Genome &genome, std::mt19937 &rng) const {
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    std::normal_distribution<float> mutDist(0.0f, params_.mutationAmplitude);
    
    // Muter les gènes individuels
    for (auto &pair : genome.genes) {
        Gene &gene = pair.second;
        if (dist(rng) < params_.mutationRate) {
            float delta = mutDist(rng);
            gene.value = std::clamp(gene.value + delta, gene.minValue, gene.maxValue);
        }
    }
    
    // Muter les blocs
    for (auto &block : genome.geneBlocks) {
        if (dist(rng) < params_.mutationRate * 0.5f) { // Probabilité réduite pour les blocs
            block.mutate(rng);
        }
    }
}

Genome ReproductionStrategy::uniformCrossover(const Genome &parent1, const Genome &parent2, 
                                              std::mt19937 &rng) const {
    Genome child;
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    
    // Collecter tous les noms de gènes des deux parents
    std::vector<std::string> allGeneNames;
    for (const auto &pair : parent1.genes) {
        allGeneNames.push_back(pair.first);
    }
    for (const auto &pair : parent2.genes) {
        if (parent1.genes.find(pair.first) == parent1.genes.end()) {
            allGeneNames.push_back(pair.first);
        }
    }
    
    if (params_.preserveBlocks) {
        // Crossover respectant les blocs
        // Déterminer quels blocs viennent de quel parent
        std::vector<bool> blockFromParent1(std::max(parent1.geneBlocks.size(), parent2.geneBlocks.size()));
        for (size_t i = 0; i < blockFromParent1.size(); ++i) {
            blockFromParent1[i] = (dist(rng) < params_.crossoverRate);
        }
        
        // Créer un set de gènes assignés aux blocs
        std::unordered_set<std::string> assignedGenes;
        
        // Copier les blocs et leurs gènes
        for (size_t i = 0; i < parent1.geneBlocks.size() && i < blockFromParent1.size(); ++i) {
            if (blockFromParent1[i] && i < parent1.geneBlocks.size()) {
                const GeneBlock &block = parent1.geneBlocks[i];
                GeneBlock newBlock;
                newBlock.block_mutability = block.block_mutability;
                
                for (const Gene* genePtr : block.genes) {
                    // Trouver le nom du gène dans parent1
                    for (const auto &pair : parent1.genes) {
                        if (&pair.second == genePtr) {
                            child.genes[pair.first] = pair.second;
                            assignedGenes.insert(pair.first);
                            newBlock.genes.push_back(&child.genes[pair.first]);
                            break;
                        }
                    }
                }
                
                if (!newBlock.genes.empty()) {
                    child.geneBlocks.push_back(newBlock);
                }
            }
        }
        
        for (size_t i = 0; i < parent2.geneBlocks.size() && i < blockFromParent1.size(); ++i) {
            if (!blockFromParent1[i] && i < parent2.geneBlocks.size()) {
                const GeneBlock &block = parent2.geneBlocks[i];
                GeneBlock newBlock;
                newBlock.block_mutability = block.block_mutability;
                
                for (const Gene* genePtr : block.genes) {
                    for (const auto &pair : parent2.genes) {
                        if (&pair.second == genePtr) {
                            if (assignedGenes.find(pair.first) == assignedGenes.end()) {
                                child.genes[pair.first] = pair.second;
                                assignedGenes.insert(pair.first);
                                newBlock.genes.push_back(&child.genes[pair.first]);
                            }
                            break;
                        }
                    }
                }
                
                if (!newBlock.genes.empty()) {
                    child.geneBlocks.push_back(newBlock);
                }
            }
        }
        
        // Copier les gènes non assignés
        for (const std::string &geneName : allGeneNames) {
            if (assignedGenes.find(geneName) == assignedGenes.end()) {
                if (dist(rng) < params_.crossoverRate) {
                    if (parent1.genes.find(geneName) != parent1.genes.end()) {
                        child.genes[geneName] = parent1.genes.at(geneName);
                    }
                } else {
                    if (parent2.genes.find(geneName) != parent2.genes.end()) {
                        child.genes[geneName] = parent2.genes.at(geneName);
                    }
                }
            }
        }
    } else {
        // Crossover uniforme simple (gène par gène)
        for (const std::string &geneName : allGeneNames) {
            if (dist(rng) < params_.crossoverRate) {
                if (parent1.genes.find(geneName) != parent1.genes.end()) {
                    child.genes[geneName] = parent1.genes.at(geneName);
                }
            } else {
                if (parent2.genes.find(geneName) != parent2.genes.end()) {
                    child.genes[geneName] = parent2.genes.at(geneName);
                }
            }
        }
    }
    
    return child;
}

Genome ReproductionStrategy::blockWiseCrossover(const Genome &parent1, const Genome &parent2,
                                                std::mt19937 &rng) const {
    Genome child;
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    
    // Copier les blocs entiers d'un parent ou l'autre
    size_t maxBlocks = std::max(parent1.geneBlocks.size(), parent2.geneBlocks.size());
    std::unordered_set<std::string> assignedGenes;
    
    for (size_t i = 0; i < maxBlocks; ++i) {
        bool fromParent1 = (dist(rng) < params_.crossoverRate);
        const Genome &sourceParent = fromParent1 ? parent1 : parent2;
        
        if (i < sourceParent.geneBlocks.size()) {
            const GeneBlock &block = sourceParent.geneBlocks[i];
            GeneBlock newBlock;
            newBlock.block_mutability = block.block_mutability;
            
            // Copier tous les gènes du bloc
            for (const Gene* genePtr : block.genes) {
                // Trouver le nom du gène
                for (const auto &pair : sourceParent.genes) {
                    if (&pair.second == genePtr) {
                        child.genes[pair.first] = pair.second;
                        assignedGenes.insert(pair.first);
                        newBlock.genes.push_back(&child.genes[pair.first]);
                        break;
                    }
                }
            }
            
            if (!newBlock.genes.empty()) {
                child.geneBlocks.push_back(newBlock);
            }
        }
    }
    
    // Copier les gènes restants non assignés
    for (const auto &pair : parent1.genes) {
        if (assignedGenes.find(pair.first) == assignedGenes.end()) {
            if (dist(rng) < params_.crossoverRate) {
                child.genes[pair.first] = pair.second;
            }
        }
    }
    
    for (const auto &pair : parent2.genes) {
        if (assignedGenes.find(pair.first) == assignedGenes.end()) {
            if (dist(rng) < 1.0f - params_.crossoverRate) {
                child.genes[pair.first] = pair.second;
            }
        }
    }
    
    return child;
}

Genome ReproductionStrategy::singlePointCrossover(const Genome &parent1, const Genome &parent2,
                                                  std::mt19937 &rng) const {
    Genome child;
    
    // Collecter les noms de gènes communs
    std::vector<std::string> geneNames;
    for (const auto &pair : parent1.genes) {
        if (parent2.genes.find(pair.first) != parent2.genes.end()) {
            geneNames.push_back(pair.first);
        }
    }
    
    if (geneNames.empty()) {
        return parent1; // Pas de gènes communs
    }
    
    // Choisir un point de coupure
    std::uniform_int_distribution<size_t> pointDist(0, geneNames.size() - 1);
    size_t cutPoint = pointDist(rng);
    
    // Copier les gènes
    for (size_t i = 0; i < geneNames.size(); ++i) {
        const std::string &geneName = geneNames[i];
        if (i < cutPoint) {
            child.genes[geneName] = parent1.genes.at(geneName);
        } else {
            child.genes[geneName] = parent2.genes.at(geneName);
        }
    }
    
    // Copier les blocs du parent dominant
    if (cutPoint < geneNames.size() / 2) {
        child.geneBlocks = parent1.geneBlocks;
    } else {
        child.geneBlocks = parent2.geneBlocks;
    }
    
    return child;
}

Genome ReproductionStrategy::twoPointCrossover(const Genome &parent1, const Genome &parent2,
                                               std::mt19937 &rng) const {
    Genome child;
    
    // Collecter les noms de gènes communs
    std::vector<std::string> geneNames;
    for (const auto &pair : parent1.genes) {
        if (parent2.genes.find(pair.first) != parent2.genes.end()) {
            geneNames.push_back(pair.first);
        }
    }
    
    if (geneNames.size() < 2) {
        return parent1;
    }
    
    // Choisir deux points de coupure
    std::uniform_int_distribution<size_t> pointDist(0, geneNames.size() - 1);
    size_t point1 = pointDist(rng);
    size_t point2 = pointDist(rng);
    
    if (point1 > point2) {
        std::swap(point1, point2);
    }
    
    // Copier les gènes : parent1 - parent2 - parent1
    for (size_t i = 0; i < geneNames.size(); ++i) {
        const std::string &geneName = geneNames[i];
        if (i < point1 || i >= point2) {
            child.genes[geneName] = parent1.genes.at(geneName);
        } else {
            child.genes[geneName] = parent2.genes.at(geneName);
        }
    }
    
    // Mélanger les blocs
    if (point2 - point1 > geneNames.size() / 2) {
        child.geneBlocks = parent2.geneBlocks;
    } else {
        child.geneBlocks = parent1.geneBlocks;
    }
    
    return child;
}

Genome ReproductionStrategy::reproduce(const Genome &parent1, const Genome &parent2,
                                       std::mt19937 &rng) const {
    Genome child;
    
    // Appliquer le crossover selon le mode
    switch (params_.crossoverMode) {
        case CrossoverMode::Uniform:
            child = uniformCrossover(parent1, parent2, rng);
            break;
        case CrossoverMode::BlockWise:
            child = blockWiseCrossover(parent1, parent2, rng);
            break;
        case CrossoverMode::SinglePoint:
            child = singlePointCrossover(parent1, parent2, rng);
            break;
        case CrossoverMode::TwoPoint:
            child = twoPointCrossover(parent1, parent2, rng);
            break;
    }
    
    // Appliquer les mutations
    applyMutation(child, rng);
    
    return child;
}

} // namespace phenolab
