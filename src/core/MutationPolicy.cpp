// MutationPolicy.cpp - Phase 3.2 Implementation
#include "core/MutationPolicy.h"
#include <cmath>
#include <algorithm>

namespace phenolab {

MutationPolicy::MutationPolicy(const MutationParams &params)
    : params_(params), currentAmplitude_(params.baseAmplitude) {}

bool MutationPolicy::mutateGene(Gene &gene, std::mt19937 &rng, float amplitude, float &changeAmount) {
    std::uniform_real_distribution<float> probDist(0.0f, 1.0f);
    
    if (probDist(rng) < gene.frequency) {
        std::normal_distribution<float> mutDist(0.0f, amplitude * gene.mutability);
        float delta = mutDist(rng);
        float oldValue = gene.value;
        gene.value = std::clamp(gene.value + delta, gene.minValue, gene.maxValue);
        changeAmount = std::abs(gene.value - oldValue);
        return changeAmount > 1e-6f;
    }
    
    changeAmount = 0.0f;
    return false;
}

MutationStats MutationPolicy::localMutation(Genome &genome, std::mt19937 &rng) {
    MutationStats stats;
    stats.totalGenes = static_cast<int>(genome.genes.size());
    
    std::vector<float> changes;
    changes.reserve(stats.totalGenes);
    
    std::uniform_real_distribution<float> probDist(0.0f, 1.0f);
    
    for (auto &pair : genome.genes) {
        Gene &gene = pair.second;
        
        if (probDist(rng) < params_.baseRate) {
            std::normal_distribution<float> mutDist(0.0f, currentAmplitude_ * gene.mutability);
            float delta = mutDist(rng);
            float oldValue = gene.value;
            gene.value = std::clamp(gene.value + delta, gene.minValue, gene.maxValue);
            float changeAmount = std::abs(gene.value - oldValue);
            
            if (changeAmount > 1e-6f) {
                stats.genesChanged++;
                changes.push_back(changeAmount);
                stats.maxChange = std::max(stats.maxChange, changeAmount);
            }
        }
    }
    
    // Calculer statistiques
    if (!changes.empty()) {
        float sum = 0.0f;
        for (float change : changes) {
            sum += change;
        }
        stats.meanChange = sum / changes.size();
        
        // Variance
        float sumSquaredDiff = 0.0f;
        for (float change : changes) {
            float diff = change - stats.meanChange;
            sumSquaredDiff += diff * diff;
        }
        stats.variance = sumSquaredDiff / changes.size();
    }
    
    return stats;
}

MutationStats MutationPolicy::blockMutation(Genome &genome, std::mt19937 &rng) {
    MutationStats stats;
    stats.totalGenes = static_cast<int>(genome.genes.size());
    
    std::uniform_real_distribution<float> probDist(0.0f, 1.0f);
    std::vector<float> changes;
    
    // Muter les blocs
    for (auto &block : genome.geneBlocks) {
        if (probDist(rng) < params_.baseRate) {
            // Générer une amplitude commune pour le bloc
            std::normal_distribution<float> mutDist(0.0f, currentAmplitude_ * block.block_mutability);
            float blockDelta = mutDist(rng);
            
            for (Gene* genePtr : block.genes) {
                if (genePtr) {
                    float oldValue = genePtr->value;
                    genePtr->value = std::clamp(genePtr->value + blockDelta, 
                                               genePtr->minValue, genePtr->maxValue);
                    float changeAmount = std::abs(genePtr->value - oldValue);
                    
                    if (changeAmount > 1e-6f) {
                        stats.genesChanged++;
                        changes.push_back(changeAmount);
                        stats.maxChange = std::max(stats.maxChange, changeAmount);
                    }
                }
            }
        }
    }
    
    // Calculer statistiques
    if (!changes.empty()) {
        float sum = 0.0f;
        for (float change : changes) {
            sum += change;
        }
        stats.meanChange = sum / changes.size();
        
        float sumSquaredDiff = 0.0f;
        for (float change : changes) {
            float diff = change - stats.meanChange;
            sumSquaredDiff += diff * diff;
        }
        stats.variance = sumSquaredDiff / changes.size();
    }
    
    return stats;
}

MutationStats MutationPolicy::globalMutation(Genome &genome, std::mt19937 &rng) {
    MutationStats stats;
    stats.totalGenes = static_cast<int>(genome.genes.size());
    
    // Générer une amplitude globale pour tous les gènes
    std::normal_distribution<float> globalDist(0.0f, currentAmplitude_);
    float globalFactor = globalDist(rng);
    
    std::vector<float> changes;
    changes.reserve(stats.totalGenes);
    
    std::uniform_real_distribution<float> probDist(0.0f, 1.0f);
    
    for (auto &pair : genome.genes) {
        Gene &gene = pair.second;
        
        if (probDist(rng) < params_.baseRate) {
            float oldValue = gene.value;
            float delta = globalFactor * gene.mutability;
            gene.value = std::clamp(gene.value + delta, gene.minValue, gene.maxValue);
            float changeAmount = std::abs(gene.value - oldValue);
            
            if (changeAmount > 1e-6f) {
                stats.genesChanged++;
                changes.push_back(changeAmount);
                stats.maxChange = std::max(stats.maxChange, changeAmount);
            }
        }
    }
    
    // Calculer statistiques
    if (!changes.empty()) {
        float sum = 0.0f;
        for (float change : changes) {
            sum += change;
        }
        stats.meanChange = sum / changes.size();
        
        float sumSquaredDiff = 0.0f;
        for (float change : changes) {
            float diff = change - stats.meanChange;
            sumSquaredDiff += diff * diff;
        }
        stats.variance = sumSquaredDiff / changes.size();
    }
    
    return stats;
}

MutationStats MutationPolicy::applyMutation(Genome &genome, std::mt19937 &rng) {
    MutationStats stats;
    
    switch (params_.policyType) {
        case MutationPolicyType::Local:
            stats = localMutation(genome, rng);
            break;
        case MutationPolicyType::Block:
            stats = blockMutation(genome, rng);
            break;
        case MutationPolicyType::Global:
            stats = globalMutation(genome, rng);
            break;
    }
    
    // Adaptation progressive si activée
    if (params_.useAdaptive) {
        adaptAmplitude();
    }
    
    return stats;
}

void MutationPolicy::adaptAmplitude() {
    currentAmplitude_ *= params_.adaptiveDecay;
    if (currentAmplitude_ < params_.minAmplitude) {
        currentAmplitude_ = params_.minAmplitude;
    }
}

float MutationPolicy::genomicDistance(const Genome &genome1, const Genome &genome2) {
    float distance = 0.0f;
    int commonGenes = 0;
    
    for (const auto &pair : genome1.genes) {
        const std::string &geneName = pair.first;
        if (genome2.genes.find(geneName) != genome2.genes.end()) {
            float diff = genome1.genes.at(geneName).value - genome2.genes.at(geneName).value;
            distance += diff * diff;
            commonGenes++;
        }
    }
    
    if (commonGenes > 0) {
        return std::sqrt(distance / commonGenes);
    }
    
    return 0.0f;
}

float MutationPolicy::measureStability(const std::vector<Genome> &generations) {
    if (generations.size() < 2) {
        return 0.0f;
    }
    
    std::vector<float> distances;
    distances.reserve(generations.size() - 1);
    
    for (size_t i = 1; i < generations.size(); ++i) {
        float dist = genomicDistance(generations[i-1], generations[i]);
        distances.push_back(dist);
    }
    
    // Calculer la variance des distances
    float meanDist = 0.0f;
    for (float dist : distances) {
        meanDist += dist;
    }
    meanDist /= distances.size();
    
    float variance = 0.0f;
    for (float dist : distances) {
        float diff = dist - meanDist;
        variance += diff * diff;
    }
    variance /= distances.size();
    
    // Stabilité = inverse de la variance (plus stable = moins de variance)
    // Normaliser pour avoir une métrique entre 0 et 1
    return 1.0f / (1.0f + variance);
}

} // namespace phenolab
