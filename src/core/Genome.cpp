/**
 * @file Genome.cpp
 * @brief Implémentation des fonctions de génération et export du Genome (Phase 3.4)
 */

#include "Genome.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace PhenoLab {

// ========================================
// Sérialisation JSON
// ========================================

std::string genomeToJSON(const Genome& genome, int indent) {
    json j = genome;
    return j.dump(indent);
}

// ========================================
// Création d'un genome par défaut
// ========================================

Genome createDefaultGenome() {
    Genome g;
    
    // Meta
    g.meta.id = "default_creature";
    g.meta.generation = 0;
    g.meta.lineage = {"root"};
    
    // Evolution avec valeurs raisonnables
    g.evolution.heritability.parameterWeight = 0.95;
    g.evolution.heritability.structuralMutationProb = 0.05;
    g.evolution.heritability.crossoverProb = 0.7;
    g.evolution.heritability.asexualProb = 0.1;
    g.evolution.heritability.elitismRate = 0.05;
    
    g.evolution.mutationOperators.numericPerturb.type = "gaussian";
    g.evolution.mutationOperators.numericPerturb.sigmaFactor = 1.0;
    g.evolution.mutationOperators.vectorPerturb.type = "gaussian";
    g.evolution.mutationOperators.vectorPerturb.sigmaFactor = 0.8;
    g.evolution.mutationOperators.swapProb = 0.02;
    g.evolution.mutationOperators.duplicateProb = 0.01;
    g.evolution.mutationOperators.deleteProb = 0.01;
    g.evolution.mutationOperators.typeMutateProb = 0.02;
    
    g.evolution.recombination.method = "twoPoint";
    g.evolution.recombination.mixingRate = 0.5;
    
    // GlobalGradients
    g.globalGradients.AP.value = 0.5;
    g.globalGradients.AP.mutationRate = 0.02;
    g.globalGradients.AP.mutationMagnitude = 0.05;
    
    g.globalGradients.DV.value = 0.5;
    g.globalGradients.DV.mutationRate = 0.02;
    g.globalGradients.DV.mutationMagnitude = 0.05;
    
    g.globalGradients.LR.value = 0.5;
    g.globalGradients.LR.mutationRate = 0.02;
    g.globalGradients.LR.mutationMagnitude = 0.05;
    
    // Organizer central
    Organizer org;
    org.id = "org_center";
    org.position = {0.0, 0.5, 0.0};
    org.radius = 0.5;
    org.intensity = 1.0;
    org.falloff = 0.8;
    org.persistence = 0.9;
    g.organizers.push_back(org);
    
    // Spine simple (3 nodes linéaires)
    Spine spine;
    spine.id = "spine_main";
    
    SpineNode node1;
    node1.pos = {0.0, 0.0, 0.0};
    node1.radius = 0.15;
    spine.nodes.push_back(node1);
    
    SpineNode node2;
    node2.pos = {0.0, 0.5, 0.0};
    node2.radius = 0.12;
    spine.nodes.push_back(node2);
    
    SpineNode node3;
    node3.pos = {0.0, 1.0, 0.0};
    node3.radius = 0.08;
    spine.nodes.push_back(node3);
    
    spine.growthRules.elongationRate = 0.8;
    spine.growthRules.radiusShrinkRate = 0.7;
    spine.growthRules.curvatureSensitivity = 0.5;
    spine.growthRules.neighborInfluence = 0.3;
    spine.growthRules.branchingProbability = 0.0;
    spine.growthRules.branchingAngleRange = {10.0, 90.0};
    spine.growthRules.radialRepetition = false;
    
    spine.physicalConstraints.rigidity = 0.7;
    spine.physicalConstraints.elasticity = 0.3;
    spine.physicalConstraints.maxBendAngle = 45.0;
    spine.physicalConstraints.maxCompression = 0.7;
    spine.physicalConstraints.breakThreshold = 0.9;
    
    spine.appearance.color = {0.5, 0.7, 0.3};
    spine.appearance.roughness = 0.5;
    spine.appearance.metallic = 0.0;
    spine.appearance.colorVariation = 0.1;
    
    spine.evoMeta.mutationRate = 0.02;
    spine.evoMeta.mutationMagnitude = 0.05;
    spine.evoMeta.structuralMutable = true;
    spine.evoMeta.persistence = 0.9;
    
    g.spines.push_back(spine);
    
    // Attachment gauche
    Attachment attLeft;
    attLeft.id = "fin_left";
    attLeft.type = "planar";
    attLeft.parentNode = 1; // Attaché au node central
    attLeft.orientation = {-1.0, 0.0, 0.0};
    attLeft.size = {0.3, 0.2};
    
    attLeft.physicalConstraints.rigidity = 0.6;
    attLeft.physicalConstraints.elasticity = 0.5;
    attLeft.physicalConstraints.maxBendAngle = 30.0;
    attLeft.physicalConstraints.maxCompression = 1.0;
    attLeft.physicalConstraints.breakThreshold = 0.85;
    
    attLeft.appearance.color = {0.3, 0.7, 0.9};
    attLeft.appearance.roughness = 0.4;
    attLeft.appearance.metallic = 0.0;
    attLeft.appearance.colorVariation = 0.05;
    
    attLeft.evoMeta.mutationRate = 0.03;
    attLeft.evoMeta.mutationMagnitude = 0.05;
    attLeft.evoMeta.structuralMutable = true;
    attLeft.evoMeta.persistence = 0.85;
    
    g.attachments.push_back(attLeft);
    
    // Attachment droit (symétrique)
    Attachment attRight = attLeft;
    attRight.id = "fin_right";
    attRight.orientation = {1.0, 0.0, 0.0};
    g.attachments.push_back(attRight);
    
    // CorrelatedBlock
    CorrelatedBlock cb;
    cb.id = 0;
    cb.members = {"spine_main", "organizers[0]", "attachments[0]", "attachments[1]"};
    cb.mutationCoupling = 0.3;
    cb.persistence = 0.85;
    g.correlatedBlocks.push_back(cb);
    
    // MultiScale
    g.multiScale.macro = {"spine_main"};
    g.multiScale.meso = {"attachments[0]", "attachments[1]"};
    g.multiScale.micro = {};
    
    return g;
}

// ========================================
// Sauvegarde / Chargement fichier
// ========================================

bool saveGenomeToFile(const std::string& filename, const Genome& genome) {
    try {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Cannot open file for writing: " << filename << std::endl;
            return false;
        }
        
        std::string jsonStr = genomeToJSON(genome, 2);
        file << jsonStr;
        file.close();
        
        if (file.fail()) {
            std::cerr << "Error: Failed to write to file: " << filename << std::endl;
            return false;
        }
        
        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception while saving genome to file: " << e.what() << std::endl;
        return false;
    }
}

Genome loadGenomeFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for reading: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string jsonStr = buffer.str();
    file.close();
    
    if (jsonStr.empty()) {
        throw std::runtime_error("File is empty: " + filename);
    }
    
    json j = json::parse(jsonStr);
    return j.get<Genome>();
}

} // namespace PhenoLab
