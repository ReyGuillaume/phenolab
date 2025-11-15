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

inline void to_json(json& j, const Meta& m) {
    j = json{{"id", m.id}, {"generation", m.generation}, {"lineage", m.lineage}};
}

inline void from_json(const json& j, Meta& m) {
    m.id = j.value("id", "");
    m.generation = j.value("generation", 0);
    m.lineage = j.value("lineage", std::vector<std::string>{});
}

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

inline void to_json(json& j, const Heritability& h) {
    j = json{{"parameterWeight", h.parameterWeight}, {"structuralMutationProb", h.structuralMutationProb},
             {"crossoverProb", h.crossoverProb}, {"asexualProb", h.asexualProb}, {"elitismRate", h.elitismRate}};
}

inline void from_json(const json& j, Heritability& h) {
    h.parameterWeight = j.value("parameterWeight", 1.0);
    h.structuralMutationProb = j.value("structuralMutationProb", 0.0);
    h.crossoverProb = j.value("crossoverProb", 0.0);
    h.asexualProb = j.value("asexualProb", 0.0);
    h.elitismRate = j.value("elitismRate", 0.0);
}

/**
 * @brief Perturbation numérique (gaussian, uniform, etc.)
 */
struct NumericPerturb {
    std::string type = "gaussian";
    double sigmaFactor = 1.0;
};

inline void to_json(json& j, const NumericPerturb& n) {
    j = json{{"type", n.type}, {"sigmaFactor", n.sigmaFactor}};
}

inline void from_json(const json& j, NumericPerturb& n) {
    n.type = j.value("type", std::string("gaussian"));
    n.sigmaFactor = j.value("sigmaFactor", 1.0);
}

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

inline void to_json(json& j, const MutationOperators& m) {
    j = json{{"numericPerturb", m.numericPerturb}, {"vectorPerturb", m.vectorPerturb},
             {"swapProb", m.swapProb}, {"duplicateProb", m.duplicateProb},
             {"deleteProb", m.deleteProb}, {"typeMutateProb", m.typeMutateProb}};
}

inline void from_json(const json& j, MutationOperators& m) {
    if (j.contains("numericPerturb")) m.numericPerturb = j["numericPerturb"].get<NumericPerturb>();
    if (j.contains("vectorPerturb")) m.vectorPerturb = j["vectorPerturb"].get<NumericPerturb>();
    m.swapProb = j.value("swapProb", 0.0);
    m.duplicateProb = j.value("duplicateProb", 0.0);
    m.deleteProb = j.value("deleteProb", 0.0);
    m.typeMutateProb = j.value("typeMutateProb", 0.0);
}

/**
 * @brief Paramètres de recombinaison génétique
 */
struct Recombination {
    std::string method = "twoPoint";
    double mixingRate = 0.5;
};

inline void to_json(json& j, const Recombination& r) {
    j = json{{"method", r.method}, {"mixingRate", r.mixingRate}};
}

inline void from_json(const json& j, Recombination& r) {
    r.method = j.value("method", std::string("twoPoint"));
    r.mixingRate = j.value("mixingRate", 0.5);
}

/**
 * @brief Configuration évolutive complète
 */
struct Evolution {
    Heritability heritability;
    MutationOperators mutationOperators;
    Recombination recombination;
};

inline void to_json(json& j, const Evolution& e) {
    j = json{{"heritability", e.heritability}, {"mutationOperators", e.mutationOperators},
             {"recombination", e.recombination}};
}

inline void from_json(const json& j, Evolution& e) {
    if (j.contains("heritability")) e.heritability = j["heritability"].get<Heritability>();
    if (j.contains("mutationOperators")) e.mutationOperators = j["mutationOperators"].get<MutationOperators>();
    if (j.contains("recombination")) e.recombination = j["recombination"].get<Recombination>();
}

/**
 * @brief Paramètre de gradient avec mutation
 */
struct GradientParam {
    double value = 0.5;
    double mutationRate = 0.0;
    double mutationMagnitude = 0.0;
};

inline void to_json(json& j, const GradientParam& g) {
    j = json{{"value", g.value}, {"mutationRate", g.mutationRate}, {"mutationMagnitude", g.mutationMagnitude}};
}

inline void from_json(const json& j, GradientParam& g) {
    g.value = j.value("value", 0.5);
    g.mutationRate = j.value("mutationRate", 0.0);
    g.mutationMagnitude = j.value("mutationMagnitude", 0.0);
}

/**
 * @brief Gradients globaux (AP: Antéro-Postérieur, DV: Dorso-Ventral, LR: Gauche-Droite)
 */
struct GlobalGradients {
    GradientParam AP;  // Antero-Posterior
    GradientParam DV;  // Dorso-Ventral
    GradientParam LR;  // Left-Right
};

inline void to_json(json& j, const GlobalGradients& g) {
    j = json{{"AP", g.AP}, {"DV", g.DV}, {"LR", g.LR}};
}

inline void from_json(const json& j, GlobalGradients& g) {
    if (j.contains("AP")) g.AP = j["AP"].get<GradientParam>();
    if (j.contains("DV")) g.DV = j["DV"].get<GradientParam>();
    if (j.contains("LR")) g.LR = j["LR"].get<GradientParam>();
}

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

inline void to_json(json& j, const Organizer& o) {
    j = json{{"id", o.id}, {"position", o.position}, {"radius", o.radius},
             {"intensity", o.intensity}, {"falloff", o.falloff}, {"persistence", o.persistence}};
}

inline void from_json(const json& j, Organizer& o) {
    o.id = j.value("id", std::string(""));
    if (j.contains("position")) o.position = j["position"].get<Vec3>();
    o.radius = j.value("radius", 0.1);
    o.intensity = j.value("intensity", 1.0);
    o.falloff = j.value("falloff", 1.0);
    o.persistence = j.value("persistence", 1.0);
}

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
    if (j.contains("pos")) n.pos = j["pos"].get<Vec3>();
    n.radius = j.value("radius", 0.0);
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

inline void to_json(json& j, const GrowthRules& g) {
    j = json{{"elongationRate", g.elongationRate}, {"radiusShrinkRate", g.radiusShrinkRate},
             {"curvatureSensitivity", g.curvatureSensitivity}, {"neighborInfluence", g.neighborInfluence},
             {"branchingProbability", g.branchingProbability}, {"branchingAngleRange", g.branchingAngleRange},
             {"radialRepetition", g.radialRepetition}};
}

inline void from_json(const json& j, GrowthRules& g) {
    g.elongationRate = j.value("elongationRate", 1.0);
    g.radiusShrinkRate = j.value("radiusShrinkRate", 1.0);
    g.curvatureSensitivity = j.value("curvatureSensitivity", 0.0);
    g.neighborInfluence = j.value("neighborInfluence", 0.0);
    g.branchingProbability = j.value("branchingProbability", 0.0);
    g.branchingAngleRange = j.value("branchingAngleRange", std::array<double, 2>{0.0, 0.0});
    g.radialRepetition = j.value("radialRepetition", false);
}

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

inline void to_json(json& j, const PhysicalConstraints& p) {
    j = json{{"rigidity", p.rigidity}, {"elasticity", p.elasticity}, {"maxBendAngle", p.maxBendAngle},
             {"maxCompression", p.maxCompression}, {"breakThreshold", p.breakThreshold}};
}

inline void from_json(const json& j, PhysicalConstraints& p) {
    p.rigidity = j.value("rigidity", 0.5);
    p.elasticity = j.value("elasticity", 0.5);
    p.maxBendAngle = j.value("maxBendAngle", 180.0);
    p.maxCompression = j.value("maxCompression", 1.0);
    p.breakThreshold = j.value("breakThreshold", 1.0);
}

/**
 * @brief Apparence visuelle (couleur, matériau)
 */
struct Appearance {
    Color color = {0.5, 0.5, 0.5};
    double roughness = 0.5;
    double metallic = 0.0;
    double colorVariation = 0.0;  // variation proportionnelle
};

inline void to_json(json& j, const Appearance& a) {
    j = json{{"color", a.color}, {"roughness", a.roughness}, {"metallic", a.metallic}, {"colorVariation", a.colorVariation}};
}

inline void from_json(const json& j, Appearance& a) {
    if (j.contains("color")) a.color = j["color"].get<Color>();
    a.roughness = j.value("roughness", 0.5);
    a.metallic = j.value("metallic", 0.0);
    a.colorVariation = j.value("colorVariation", 0.0);
}

/**
 * @brief Métadonnées évolutives (taux de mutation, persistence)
 */
struct EvoMeta {
    double mutationRate = 0.01;
    double mutationMagnitude = 0.01;
    bool structuralMutable = true;
    double persistence = 1.0;
};

inline void to_json(json& j, const EvoMeta& e) {
    j = json{{"mutationRate", e.mutationRate}, {"mutationMagnitude", e.mutationMagnitude},
             {"structuralMutable", e.structuralMutable}, {"persistence", e.persistence}};
}

inline void from_json(const json& j, EvoMeta& e) {
    e.mutationRate = j.value("mutationRate", 0.01);
    e.mutationMagnitude = j.value("mutationMagnitude", 0.01);
    e.structuralMutable = j.value("structuralMutable", true);
    e.persistence = j.value("persistence", 1.0);
}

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
    s.id = j.value("id", std::string(""));
    if (j.contains("nodes")) s.nodes = j["nodes"].get<std::vector<SpineNode>>();
    if (j.contains("growthRules")) s.growthRules = j["growthRules"].get<GrowthRules>();
    if (j.contains("physicalConstraints")) s.physicalConstraints = j["physicalConstraints"].get<PhysicalConstraints>();
    if (j.contains("appearance")) s.appearance = j["appearance"].get<Appearance>();
    if (j.contains("evoMeta")) s.evoMeta = j["evoMeta"].get<EvoMeta>();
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

inline void to_json(json& j, const Attachment& a) {
    j = json{{"id", a.id}, {"type", a.type}, {"parentNode", a.parentNode}, {"orientation", a.orientation},
             {"size", a.size}, {"physicalConstraints", a.physicalConstraints},
             {"appearance", a.appearance}, {"evoMeta", a.evoMeta}};
}

inline void from_json(const json& j, Attachment& a) {
    a.id = j.value("id", std::string(""));
    a.type = j.value("type", std::string("planar"));
    a.parentNode = j.value("parentNode", -1);
    if (j.contains("orientation")) a.orientation = j["orientation"].get<Vec3>();
    a.size = j.value("size", std::array<double, 2>{0.1, 0.1});
    if (j.contains("physicalConstraints")) a.physicalConstraints = j["physicalConstraints"].get<PhysicalConstraints>();
    if (j.contains("appearance")) a.appearance = j["appearance"].get<Appearance>();
    if (j.contains("evoMeta")) a.evoMeta = j["evoMeta"].get<EvoMeta>();
}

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

inline void to_json(json& j, const CorrelatedBlock& c) {
    j = json{{"id", c.id}, {"members", c.members}, {"mutationCoupling", c.mutationCoupling}, {"persistence", c.persistence}};
}

inline void from_json(const json& j, CorrelatedBlock& c) {
    c.id = j.value("id", 0);
    c.members = j.value("members", std::vector<std::string>{});
    c.mutationCoupling = j.value("mutationCoupling", 0.0);
    c.persistence = j.value("persistence", 1.0);
}

/**
 * @brief Organisation multi-échelle (macro, meso, micro)
 */
struct MultiScale {
    std::vector<std::string> macro;
    std::vector<std::string> meso;
    std::vector<std::string> micro;
};

inline void to_json(json& j, const MultiScale& m) {
    j = json{{"macro", m.macro}, {"meso", m.meso}, {"micro", m.micro}};
}

inline void from_json(const json& j, MultiScale& m) {
    m.macro = j.value("macro", std::vector<std::string>{});
    m.meso = j.value("meso", std::vector<std::string>{});
    m.micro = j.value("micro", std::vector<std::string>{});
}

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
    if (j.contains("meta")) g.meta = j["meta"].get<Meta>();
    if (j.contains("evolution")) g.evolution = j["evolution"].get<Evolution>();
    if (j.contains("globalGradients")) g.globalGradients = j["globalGradients"].get<GlobalGradients>();
    if (j.contains("organizers")) g.organizers = j["organizers"].get<std::vector<Organizer>>();
    if (j.contains("spines")) g.spines = j["spines"].get<std::vector<Spine>>();
    if (j.contains("attachments")) g.attachments = j["attachments"].get<std::vector<Attachment>>();
    if (j.contains("correlatedBlocks")) g.correlatedBlocks = j["correlatedBlocks"].get<std::vector<CorrelatedBlock>>();
    if (j.contains("multiScale")) g.multiScale = j["multiScale"].get<MultiScale>();
}

// ========================================
// API de génération et export (Phase 3.4)
// ========================================

/**
 * @brief Convertit un Genome en JSON avec indentation
 * @param genome Le genome à sérialiser
 * @param indent Nombre d'espaces d'indentation (défaut: 2)
 * @return String JSON formatée
 */
std::string genomeToJSON(const Genome& genome, int indent = 2);

/**
 * @brief Crée un genome par défaut valide et minimal
 * @return Genome avec spine simple, organizer, attachments basiques
 */
Genome createDefaultGenome();

/**
 * @brief Sauvegarde un genome dans un fichier JSON
 * @param filename Chemin du fichier de destination
 * @param genome Le genome à sauvegarder
 * @return true si succès, false si erreur I/O
 */
bool saveGenomeToFile(const std::string& filename, const Genome& genome);

/**
 * @brief Charge un genome depuis un fichier JSON
 * @param filename Chemin du fichier source
 * @return Genome chargé (ou exception si erreur)
 */
Genome loadGenomeFromFile(const std::string& filename);

} // namespace PhenoLab
