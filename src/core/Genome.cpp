// Genome.cpp - Implementation Phase 1.1
#include "core/Genome.h"
#include "utils/JsonParser.h"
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
    // Parser les paramètres globaux
    float tempMutationRate, tempMutationAmplitude;
    if (JsonParser::parseFloat(jsonStr, "mutationRate", tempMutationRate)) {
        mutationRate = tempMutationRate;
    }
    if (JsonParser::parseFloat(jsonStr, "mutationAmplitude", tempMutationAmplitude)) {
        mutationAmplitude = tempMutationAmplitude;
    }
    
    // Lister tous les gènes
    std::vector<std::string> geneNames = JsonParser::listGeneNames(jsonStr);
    if (geneNames.empty()) {
        return false; // Pas de gènes trouvés
    }
    
    // Parser chaque gène
    genes.clear();
    for (const auto &geneName : geneNames) {
        float value, mutability, frequency, minValue, maxValue;
        if (JsonParser::parseGeneObject(jsonStr, geneName, value, mutability, frequency, minValue, maxValue)) {
            genes[geneName] = Gene(value, mutability, frequency, minValue, maxValue);
        }
    }
    
    // Note: Les blocs corrélés ne sont pas stockés dans le JSON
    // Ils devront être reconstruits manuellement ou via une factory
    
    return !genes.empty();
}

bool Genome::deserializeText(const std::string &textStr) {
    std::istringstream iss(textStr);
    std::string line;
    
    genes.clear();
    
    while (std::getline(iss, line)) {
        // Ignorer les lignes vides et commentaires
        line = line.substr(0, line.find('#')); // Supprimer commentaires
        if (line.empty()) continue;
        
        // Trouver le signe =
        size_t eqPos = line.find('=');
        if (eqPos == std::string::npos) continue;
        
        std::string key = line.substr(0, eqPos);
        std::string value = line.substr(eqPos + 1);
        
        // Trim
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);
        
        if (key.empty() || value.empty()) continue;
        
        // Parser les paramètres globaux
        if (key == "mutationRate") {
            try { mutationRate = std::stof(value); } catch (...) {}
            continue;
        }
        if (key == "mutationAmplitude") {
            try { mutationAmplitude = std::stof(value); } catch (...) {}
            continue;
        }
        
        // Pour les gènes, format: geneName=value
        // Utiliser valeurs par défaut pour mutability, frequency, etc.
        try {
            float val = std::stof(value);
            genes[key] = Gene(val, 0.05f, 0.01f, 0.0f, 1.0f);
        } catch (...) {
            // Ignorer les valeurs non parsables
        }
    }
    
    return !genes.empty();
}

void Genome::validate() {
    for (auto &genePair : genes) {
        Gene &gene = genePair.second;
        gene.value = std::clamp(gene.value, gene.minValue, gene.maxValue);
    }
}

} // namespace phenolab
