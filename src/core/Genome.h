/**
 * @file Genome.h
 * @brief Genome V7 - Structures complètes (Phase 3.1)
 * 
 * Contient toutes les structures pour représenter un génome évolutif :
 * - Meta, Evolution, GlobalGradients
 * - Organizers, Spines, Attachments
 * - CorrelatedBlocks, MultiScale
 */

#pragma once

#include "GenomeTypes.h"
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <array>

namespace PhenoLab {

using json = nlohmann::json;

// ========================================
// STRUCTURES ÉVOLUTIVES
// ========================================

/**
 * @brief Métadonnées d'un individu
 */
struct Meta {
    std::string id;
    int generation = 0;
    std::vector<std::string> lineage;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Meta, id, generation, lineage)

/**
 * @brief Paramètres d'héritabilité
 */
struct Heritability {
    double parameterWeight = 1.0;
    double structuralMutationProb = 0.0;
    double crossoverProb = 0.0;
    double asexualProb = 0.0;
    double elitismRate = 0.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Heritability, parameterWeight, structuralMutationProb, 
                                   crossoverProb, asexualProb, elitismRate)

/**
 * @brief Perturbation numérique (gaussian, uniform, etc.)
 */
struct NumericPerturb {
    std::string type = "gaussian";
    double sigmaFactor = 1.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NumericPerturb, type, sigmaFactor)

/**
 * @brief Opérateurs de mutation
 */
struct MutationOperators {
    NumericPerturb numericPerturb;
    NumericPerturb vectorPerturb;
    double swapProb = 0.0;
    double duplicateProb = 0.0;
    double deleteProb = 0.0;
    double typeMutateProb = 0.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MutationOperators, numericPerturb, vectorPerturb, 
                                   swapProb, duplicateProb, deleteProb, typeMutateProb)

/**
 * @brief Paramètres de recombinaison génétique
 */
struct Recombination {
    std::string method = "twoPoint";
    double mixingRate = 0.5;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Recombination, method, mixingRate)

/**
 * @brief Configuration évolutive complète
 */
struct Evolution {
    Heritability heritability;
    MutationOperators mutationOperators;
    Recombination recombination;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Evolution, heritability, mutationOperators, recombination)

/**
 * @brief Paramètre de gradient avec mutation
 */
struct GradientParam {
    double value = 0.5;
    double mutationRate = 0.0;
    double mutationMagnitude = 0.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GradientParam, value, mutationRate, mutationMagnitude)

/**
 * @brief Gradients globaux (AP: Antéro-Postérieur, DV: Dorso-Ventral, LR: Gauche-Droite)
 */
struct GlobalGradients {
    GradientParam AP;  // Antero-Posterior
    GradientParam DV;  // Dorso-Ventral
    GradientParam LR;  // Left-Right
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GlobalGradients, AP, DV, LR)

// ========================================
// STRUCTURES MORPHOLOGIQUES
// ========================================

/**
 * @brief Organizer : point d'influence morphogénétique
 */
struct Organizer {
    std::string id;
    Vec3 position;
    double radius = 0.1;
    double intensity = 1.0;
    double falloff = 1.0;
    double persistence = 1.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Organizer, id, position, radius, intensity, falloff, persistence)

/**
 * @brief Node d'un spine (position + rayon)
 */
struct SpineNode {
    Vec3 pos;
    double radius = 0.0;
};

inline void to_json(json& j, const SpineNode& n) {
    j = json{{"pos", n.pos}, {"radius", n.radius}};
}

inline void from_json(const json& j, SpineNode& n) {
    if (j.contains("pos")) n.pos = j.at("pos").get<Vec3>();
    if (j.contains("radius")) n.radius = j.at("radius").get<double>();
}

/**
 * @brief Règles de croissance pour un spine
 */
struct GrowthRules {
    double elongationRate = 1.0;
    double radiusShrinkRate = 1.0;
    double curvatureSensitivity = 0.0;
    double neighborInfluence = 0.0;
    double branchingProbability = 0.0;
    std::array<double, 2> branchingAngleRange = {0.0, 0.0};
    bool radialRepetition = false;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GrowthRules, elongationRate, radiusShrinkRate, 
                                   curvatureSensitivity, neighborInfluence, 
                                   branchingProbability, branchingAngleRange, radialRepetition)

/**
 * @brief Contraintes physiques (rigidité, flexibilité, limites)
 */
struct PhysicalConstraints {
    double rigidity = 0.5;
    double elasticity = 0.5;
    double maxBendAngle = 180.0;  // degrés
    double maxCompression = 1.0;
    double breakThreshold = 1.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PhysicalConstraints, rigidity, elasticity, 
                                   maxBendAngle, maxCompression, breakThreshold)

/**
 * @brief Apparence visuelle (couleur, matériau)
 */
struct Appearance {
    Color color = {0.5, 0.5, 0.5};
    double roughness = 0.5;
    double metallic = 0.0;
    double colorVariation = 0.0;  // variation proportionnelle
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Appearance, color, roughness, metallic, colorVariation)

/**
 * @brief Métadonnées évolutives (taux de mutation, persistence)
 */
struct EvoMeta {
    double mutationRate = 0.01;
    double mutationMagnitude = 0.01;
    bool structuralMutable = true;
    double persistence = 1.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(EvoMeta, mutationRate, mutationMagnitude, 
                                   structuralMutable, persistence)

/**
 * @brief Spine : structure squelettique principale
 */
struct Spine {
    std::string id;
    std::vector<SpineNode> nodes;
    GrowthRules growthRules;
    PhysicalConstraints physicalConstraints;
    Appearance appearance;
    EvoMeta evoMeta;
};

inline void to_json(json& j, const Spine& s) {
    j = json{
        {"id", s.id},
        {"nodes", s.nodes},
        {"growthRules", s.growthRules},
        {"physicalConstraints", s.physicalConstraints},
        {"appearance", s.appearance},
        {"evoMeta", s.evoMeta}
    };
}

inline void from_json(const json& j, Spine& s) {
    if (j.contains("id")) s.id = j.at("id").get<std::string>();
    if (j.contains("nodes")) s.nodes = j.at("nodes").get<std::vector<SpineNode>>();
    if (j.contains("growthRules")) s.growthRules = j.at("growthRules").get<GrowthRules>();
    if (j.contains("physicalConstraints")) s.physicalConstraints = j.at("physicalConstraints").get<PhysicalConstraints>();
    if (j.contains("appearance")) s.appearance = j.at("appearance").get<Appearance>();
    if (j.contains("evoMeta")) s.evoMeta = j.at("evoMeta").get<EvoMeta>();
}

/**
 * @brief Attachment : appendice attaché à un spine node
 */
struct Attachment {
    std::string id;
    std::string type;  // "planar" | "cylindrical" | etc.
    int parentNode = -1;  // index dans spine.nodes
    Vec3 orientation = {1, 0, 0};
    std::array<double, 2> size = {0.1, 0.1};
    PhysicalConstraints physicalConstraints;
    Appearance appearance;
    EvoMeta evoMeta;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Attachment, id, type, parentNode, orientation, size,
                                   physicalConstraints, appearance, evoMeta)

// ========================================
// STRUCTURES DE COHÉRENCE
// ========================================

/**
 * @brief Bloc corrélé : éléments qui mutent ensemble
 */
struct CorrelatedBlock {
    int id = 0;
    std::vector<std::string> members;  // "spine-main", "organizers[0]", etc.
    double mutationCoupling = 0.0;
    double persistence = 1.0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CorrelatedBlock, id, members, mutationCoupling, persistence)

/**
 * @brief Organisation multi-échelle (macro, meso, micro)
 */
struct MultiScale {
    std::vector<std::string> macro;
    std::vector<std::string> meso;
    std::vector<std::string> micro;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MultiScale, macro, meso, micro)

// ========================================
// GENOME COMPLET
// ========================================

/**
 * @brief Genome V7 : structure complète d'un individu
 */
struct Genome {
    Meta meta;
    Evolution evolution;
    GlobalGradients globalGradients;
    std::vector<Organizer> organizers;
    std::vector<Spine> spines;
    std::vector<Attachment> attachments;
    std::vector<CorrelatedBlock> correlatedBlocks;
    MultiScale multiScale;
};

inline void to_json(json& j, const Genome& g) {
    j = json{
        {"meta", g.meta},
        {"evolution", g.evolution},
        {"globalGradients", g.globalGradients},
        {"organizers", g.organizers},
        {"spines", g.spines},
        {"attachments", g.attachments},
        {"correlatedBlocks", g.correlatedBlocks},
        {"multiScale", g.multiScale}
    };
}

inline void from_json(const json& j, Genome& g) {
    if (j.contains("meta")) g.meta = j.at("meta").get<Meta>();
    if (j.contains("evolution")) g.evolution = j.at("evolution").get<Evolution>();
    if (j.contains("globalGradients")) g.globalGradients = j.at("globalGradients").get<GlobalGradients>();
    if (j.contains("organizers")) g.organizers = j.at("organizers").get<std::vector<Organizer>>();
    if (j.contains("spines")) g.spines = j.at("spines").get<std::vector<Spine>>();
    if (j.contains("attachments")) g.attachments = j.at("attachments").get<std::vector<Attachment>>();
    if (j.contains("correlatedBlocks")) g.correlatedBlocks = j.at("correlatedBlocks").get<std::vector<CorrelatedBlock>>();
    if (j.contains("multiScale")) g.multiScale = j.at("multiScale").get<MultiScale>();
}

} // namespace PhenoLab
