// Genome.cpp - Implementation Phase 1.1
#include "core/Genome.h"
#include <sstream>
#include <algorithm>

namespace phenolab {

Genome::Genome() {
    // Constructeur par défaut - génome vide
}

void Genome::mutateChild(std::mt19937 &rng) {
    for (auto &block : geneBlocks) {
        block.mutate(rng);
    }
}

Genome Genome::crossover(const Genome &other, std::mt19937 &rng) const {
    Genome child = *this;
    std::bernoulli_distribution chooseOther(0.5);
    
    for (auto &genePair : child.genes) {
        const std::string &geneName = genePair.first;
        if (other.hasGene(geneName) && chooseOther(rng)) {
            genePair.second.value = other.genes.at(geneName).value;
        }
    }
    
    return child;
}

std::string Genome::serialize() const {
    std::ostringstream oss;
    oss << "{\n";
    oss << "  \"mutationRate\": " << mutationRate << ",\n";
    oss << "  \"mutationAmplitude\": " << mutationAmplitude << ",\n";
    oss << "  \"genes\": {\n";
    
    bool first = true;
    for (const auto &genePair : genes) {
        if (!first) oss << ",\n";
        first = false;
        
        const std::string &name = genePair.first;
        const Gene &gene = genePair.second;
        
        oss << "    \"" << name << "\": {\n";
        oss << "      \"value\": " << gene.value << ",\n";
        oss << "      \"mutability\": " << gene.mutability << ",\n";
        oss << "      \"frequency\": " << gene.frequency << ",\n";
        oss << "      \"minValue\": " << gene.minValue << ",\n";
        oss << "      \"maxValue\": " << gene.maxValue << "\n";
        oss << "    }";
    }
    
    oss << "\n  }\n";
    oss << "}\n";
    
    return oss.str();
}

bool Genome::deserialize(const std::string &jsonStr) {
    // Implémentation simple pour Phase 1.1
    // Parser JSON complet sera implémenté en Phase 1.2
    return false;
}

void Genome::validate() {
    for (auto &genePair : genes) {
        Gene &gene = genePair.second;
        gene.value = std::clamp(gene.value, gene.minValue, gene.maxValue);
    }
}

} // namespace phenolab
