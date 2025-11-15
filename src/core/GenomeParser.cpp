/**
 * @file GenomeParser.cpp
 * @brief Implémentation du parser Genome V7 (Phase 3.2)
 */

#include "GenomeParser.h"
#include <iostream>
#include <sstream>

namespace PhenoLab {

using json = nlohmann::json;

// ========================================
// API publique
// ========================================

ParseResult GenomeParser::parseFromJSON(const std::string& jsonString) {
    try {
        json j = json::parse(jsonString);
        return parseFromJSON(j);
    } catch (const json::parse_error& e) {
        ParseResult result;
        result.errors.push_back(ParseError(
            ErrorLevel::ERROR,
            "root",
            "JSON syntax error: " + std::string(e.what()),
            "Check for missing commas, brackets, or quotes"
        ));
        return result;
    }
}

ParseResult GenomeParser::parseFromJSON(const json& j) {
    GenomeParser parser;
    return parser.parseInternal(j);
}

// ========================================
// Parsing interne avec validation
// ========================================

ParseResult GenomeParser::parseInternal(const json& j) {
    errors_.clear();
    
    if (!j.is_object()) {
        addErrorMsg("root", "JSON must be an object", "Wrap genome data in {}");
        return ParseResult{{}, errors_};
    }
    
    Genome genome;
    
    // 1. Valider et parser Meta
    if (!validateRequired(j, "meta")) {
        addWarning("meta", "Missing 'meta' field", "Will use default meta values");
    } else if (!validateMeta(j["meta"])) {
        // Erreurs déjà ajoutées par validateMeta
    } else {
        genome.meta = j["meta"].get<Meta>();
    }
    
    // 2. Valider et parser Evolution
    if (!validateRequired(j, "evolution")) {
        addWarning("evolution", "Missing 'evolution' field", "Will use default evolution parameters");
    } else if (!validateEvolution(j["evolution"])) {
        // Erreurs déjà ajoutées
    } else {
        genome.evolution = j["evolution"].get<Evolution>();
    }
    
    // 3. Valider et parser GlobalGradients
    if (!validateRequired(j, "globalGradients")) {
        addWarning("globalGradients", "Missing 'globalGradients' field", "Will use default gradients (0.5)");
    } else if (!validateGlobalGradients(j["globalGradients"])) {
        // Erreurs déjà ajoutées
    } else {
        genome.globalGradients = j["globalGradients"].get<GlobalGradients>();
    }
    
    // 4. Valider et parser Organizers
    if (j.contains("organizers")) {
        if (!j["organizers"].is_array()) {
            addErrorMsg("organizers", "Must be an array", "Use [] for empty list");
        } else {
            const auto& orgs = j["organizers"];
            for (size_t i = 0; i < orgs.size(); ++i) {
                if (validateOrganizer(orgs[i], static_cast<int>(i))) {
                    genome.organizers.push_back(orgs[i].get<Organizer>());
                }
            }
        }
    }
    
    // 5. Valider et parser Spines
    if (j.contains("spines")) {
        if (!j["spines"].is_array()) {
            addErrorMsg("spines", "Must be an array", "Use [] for empty list");
        } else {
            const auto& spines = j["spines"];
            for (size_t i = 0; i < spines.size(); ++i) {
                if (validateSpine(spines[i], static_cast<int>(i))) {
                    genome.spines.push_back(spines[i].get<Spine>());
                }
            }
        }
    }
    
    // 6. Valider et parser Attachments (nécessite spines déjà parsés)
    if (j.contains("attachments")) {
        if (!j["attachments"].is_array()) {
            addErrorMsg("attachments", "Must be an array", "Use [] for empty list");
        } else {
            const auto& atts = j["attachments"];
            for (size_t i = 0; i < atts.size(); ++i) {
                if (validateAttachment(atts[i], static_cast<int>(i), genome)) {
                    genome.attachments.push_back(atts[i].get<Attachment>());
                }
            }
        }
    }
    
    // 7. Valider et parser CorrelatedBlocks
    if (j.contains("correlatedBlocks")) {
        if (!j["correlatedBlocks"].is_array()) {
            addErrorMsg("correlatedBlocks", "Must be an array", "Use [] for empty list");
        } else {
            const auto& blocks = j["correlatedBlocks"];
            for (size_t i = 0; i < blocks.size(); ++i) {
                if (validateCorrelatedBlock(blocks[i], static_cast<int>(i))) {
                    genome.correlatedBlocks.push_back(blocks[i].get<CorrelatedBlock>());
                }
            }
        }
    }
    
    // 8. Valider et parser MultiScale
    if (j.contains("multiScale")) {
        if (validateMultiScale(j["multiScale"])) {
            genome.multiScale = j["multiScale"].get<MultiScale>();
        }
    }
    
    // Construire résultat
    ParseResult result;
    result.errors = errors_;
    
    // Si pas d'erreurs ERROR, retourner le genome
    bool hasErrorLevel = false;
    for (const auto& err : errors_) {
        if (err.level == ErrorLevel::ERROR) {
            hasErrorLevel = true;
            break;
        }
    }
    
    if (!hasErrorLevel) {
        result.genome = genome;
    }
    
    return result;
}

// ========================================
// Validation de ranges
// ========================================

bool GenomeParser::validateProbability(double value, const std::string& field) {
    if (value < 0.0 || value > 1.0) {
        addErrorMsg(field, "Probability must be in [0, 1], got " + std::to_string(value),
                    "Use a value between 0.0 and 1.0");
        return false;
    }
    return true;
}

bool GenomeParser::validatePositive(double value, const std::string& field, const std::string& name) {
    if (value <= 0.0) {
        addErrorMsg(field, name + " must be positive, got " + std::to_string(value),
                    "Use a value > 0");
        return false;
    }
    return true;
}

bool GenomeParser::validateNonNegative(double value, const std::string& field, const std::string& name) {
    if (value < 0.0) {
        addErrorMsg(field, name + " must be non-negative, got " + std::to_string(value),
                    "Use a value >= 0");
        return false;
    }
    return true;
}

bool GenomeParser::validateRange(double value, double min, double max, const std::string& field, const std::string& name) {
    if (value < min || value > max) {
        std::ostringstream oss;
        oss << name << " must be in [" << min << ", " << max << "], got " << value;
        addErrorMsg(field, oss.str(), "Adjust value to be within valid range");
        return false;
    }
    return true;
}

bool GenomeParser::validateRequired(const json& j, const std::string& field, const std::string& parent) {
    if (!j.contains(field)) {
        std::string fullPath = parent.empty() ? field : parent + "." + field;
        return false;
    }
    return true;
}

// ========================================
// Validation de structures
// ========================================

bool GenomeParser::validateVec3(const json& j, const std::string& field) {
    if (!j.is_array()) {
        addErrorMsg(field, "Vec3 must be an array [x, y, z]", "Use [0.0, 0.0, 0.0] format");
        return false;
    }
    if (j.size() != 3) {
        addErrorMsg(field, "Vec3 must have exactly 3 elements, got " + std::to_string(j.size()),
                    "Use [x, y, z] with 3 numbers");
        return false;
    }
    for (size_t i = 0; i < 3; ++i) {
        if (!j[i].is_number()) {
            addErrorMsg(field + "[" + std::to_string(i) + "]", "Must be a number",
                        "Use numeric values for coordinates");
            return false;
        }
    }
    return true;
}

bool GenomeParser::validateMeta(const json& j) {
    if (!j.is_object()) {
        addErrorMsg("meta", "Must be an object", "Use {} with id, generation, lineage");
        return false;
    }
    
    bool valid = true;
    
    // id obligatoire
    if (!validateRequired(j, "id", "meta")) {
        addErrorMsg("meta.id", "Required field missing", "Add an id string");
        valid = false;
    } else if (!j["id"].is_string()) {
        addErrorMsg("meta.id", "Must be a string", "Use a text identifier");
        valid = false;
    }
    
    // generation optionnel mais doit être un nombre
    if (j.contains("generation")) {
        if (!j["generation"].is_number_integer()) {
            addErrorMsg("meta.generation", "Must be an integer", "Use a whole number");
            valid = false;
        } else {
            int gen = j["generation"].get<int>();
            if (gen < 0) {
                addErrorMsg("meta.generation", "Must be non-negative, got " + std::to_string(gen),
                            "Use 0 or positive integer");
                valid = false;
            }
        }
    }
    
    // lineage optionnel mais doit être un array de strings
    if (j.contains("lineage")) {
        if (!j["lineage"].is_array()) {
            addErrorMsg("meta.lineage", "Must be an array of strings", "Use [\"parent1\", \"parent2\"]");
            valid = false;
        } else {
            const auto& lineage = j["lineage"];
            for (size_t i = 0; i < lineage.size(); ++i) {
                if (!lineage[i].is_string()) {
                    addErrorMsg("meta.lineage[" + std::to_string(i) + "]", "Must be a string",
                                "Use text identifiers for lineage");
                    valid = false;
                }
            }
        }
    }
    
    return valid;
}

bool GenomeParser::validateEvolution(const json& j) {
    if (!j.is_object()) {
        addErrorMsg("evolution", "Must be an object", "Use {} with heritability, mutationOperators, recombination");
        return false;
    }
    
    bool valid = true;
    
    // Valider heritability
    if (j.contains("heritability")) {
        const auto& h = j["heritability"];
        if (!h.is_object()) {
            addErrorMsg("evolution.heritability", "Must be an object", "Use {} with probability fields");
            valid = false;
        } else {
            // Valider probabilities
            for (const auto& field : {"structuralMutationProb", "crossoverProb", "asexualProb", "elitismRate"}) {
                if (h.contains(field) && h[field].is_number()) {
                    if (!validateProbability(h[field].get<double>(), std::string("evolution.heritability.") + field)) {
                        valid = false;
                    }
                }
            }
        }
    }
    
    // Valider mutationOperators
    if (j.contains("mutationOperators")) {
        const auto& m = j["mutationOperators"];
        if (!m.is_object()) {
            addErrorMsg("evolution.mutationOperators", "Must be an object", "Use {} with probability fields");
            valid = false;
        } else {
            // Valider probabilities
            for (const auto& field : {"swapProb", "duplicateProb", "deleteProb", "typeMutateProb"}) {
                if (m.contains(field) && m[field].is_number()) {
                    if (!validateProbability(m[field].get<double>(), std::string("evolution.mutationOperators.") + field)) {
                        valid = false;
                    }
                }
            }
        }
    }
    
    return valid;
}

bool GenomeParser::validateGlobalGradients(const json& j) {
    if (!j.is_object()) {
        addErrorMsg("globalGradients", "Must be an object", "Use {} with AP, DV, LR fields");
        return false;
    }
    
    bool valid = true;
    
    for (const auto& axis : {"AP", "DV", "LR"}) {
        if (j.contains(axis)) {
            const auto& grad = j[axis];
            if (!grad.is_object()) {
                addErrorMsg(std::string("globalGradients.") + axis, "Must be an object",
                            "Use {} with value, mutationRate, mutationMagnitude");
                valid = false;
            } else {
                // Valider value in [0, 1]
                if (grad.contains("value") && grad["value"].is_number()) {
                    if (!validateRange(grad["value"].get<double>(), 0.0, 1.0,
                                      std::string("globalGradients.") + axis + ".value", "gradient value")) {
                        valid = false;
                    }
                }
                // Valider mutationRate >= 0
                if (grad.contains("mutationRate") && grad["mutationRate"].is_number()) {
                    if (!validateNonNegative(grad["mutationRate"].get<double>(),
                                            std::string("globalGradients.") + axis + ".mutationRate", "mutationRate")) {
                        valid = false;
                    }
                }
                // Valider mutationMagnitude >= 0
                if (grad.contains("mutationMagnitude") && grad["mutationMagnitude"].is_number()) {
                    if (!validateNonNegative(grad["mutationMagnitude"].get<double>(),
                                            std::string("globalGradients.") + axis + ".mutationMagnitude", "mutationMagnitude")) {
                        valid = false;
                    }
                }
            }
        }
    }
    
    return valid;
}

bool GenomeParser::validateOrganizer(const json& j, int index) {
    std::string prefix = "organizers[" + std::to_string(index) + "]";
    
    if (!j.is_object()) {
        addErrorMsg(prefix, "Must be an object", "Use {} with id, position, radius, etc.");
        return false;
    }
    
    bool valid = true;
    
    // id obligatoire
    if (!validateRequired(j, "id", prefix)) {
        addErrorMsg(prefix + ".id", "Required field missing", "Add an id string");
        valid = false;
    } else if (!j["id"].is_string()) {
        addErrorMsg(prefix + ".id", "Must be a string", "Use a text identifier");
        valid = false;
    }
    
    // position obligatoire
    if (!validateRequired(j, "position", prefix)) {
        addErrorMsg(prefix + ".position", "Required field missing", "Add position [x, y, z]");
        valid = false;
    } else if (!validateVec3(j["position"], prefix + ".position")) {
        valid = false;
    }
    
    // radius > 0
    if (j.contains("radius") && j["radius"].is_number()) {
        if (!validatePositive(j["radius"].get<double>(), prefix + ".radius", "radius")) {
            valid = false;
        }
    }
    
    // intensity, falloff, persistence >= 0
    for (const auto& field : {"intensity", "falloff", "persistence"}) {
        if (j.contains(field) && j[field].is_number()) {
            if (!validateNonNegative(j[field].get<double>(), prefix + "." + field, field)) {
                valid = false;
            }
        }
    }
    
    return valid;
}

bool GenomeParser::validateSpine(const json& j, int index) {
    std::string prefix = "spines[" + std::to_string(index) + "]";
    
    if (!j.is_object()) {
        addErrorMsg(prefix, "Must be an object", "Use {} with id, nodes, etc.");
        return false;
    }
    
    bool valid = true;
    
    // id obligatoire
    if (!validateRequired(j, "id", prefix)) {
        addErrorMsg(prefix + ".id", "Required field missing", "Add an id string");
        valid = false;
    } else if (!j["id"].is_string()) {
        addErrorMsg(prefix + ".id", "Must be a string", "Use a text identifier");
        valid = false;
    }
    
    // nodes obligatoire et non vide
    if (!validateRequired(j, "nodes", prefix)) {
        addErrorMsg(prefix + ".nodes", "Required field missing", "Add nodes array");
        valid = false;
    } else if (!j["nodes"].is_array()) {
        addErrorMsg(prefix + ".nodes", "Must be an array", "Use [{pos:[x,y,z], radius:r}, ...]");
        valid = false;
    } else {
        const auto& nodes = j["nodes"];
        if (nodes.empty()) {
            addErrorMsg(prefix + ".nodes", "Cannot be empty", "Add at least one node");
            valid = false;
        } else {
            // Valider chaque node
            for (size_t i = 0; i < nodes.size(); ++i) {
                std::string nodePrefix = prefix + ".nodes[" + std::to_string(i) + "]";
                const auto& node = nodes[i];
                
                if (!node.is_object()) {
                    addErrorMsg(nodePrefix, "Must be an object", "Use {pos:[x,y,z], radius:r}");
                    valid = false;
                    continue;
                }
                
                // pos obligatoire
                if (!validateRequired(node, "pos", nodePrefix)) {
                    addErrorMsg(nodePrefix + ".pos", "Required field missing", "Add pos [x,y,z]");
                    valid = false;
                } else if (!validateVec3(node["pos"], nodePrefix + ".pos")) {
                    valid = false;
                }
                
                // radius >= 0
                if (node.contains("radius") && node["radius"].is_number()) {
                    if (!validateNonNegative(node["radius"].get<double>(), nodePrefix + ".radius", "radius")) {
                        valid = false;
                    }
                }
            }
        }
    }
    
    // Valider physicalConstraints si présents
    if (j.contains("physicalConstraints")) {
        const auto& pc = j["physicalConstraints"];
        if (pc.is_object()) {
            // rigidity, elasticity in [0, 1]
            for (const auto& field : {"rigidity", "elasticity"}) {
                if (pc.contains(field) && pc[field].is_number()) {
                    if (!validateRange(pc[field].get<double>(), 0.0, 1.0,
                                      prefix + ".physicalConstraints." + field, field)) {
                        valid = false;
                    }
                }
            }
            
            // maxBendAngle in [0, 180]
            if (pc.contains("maxBendAngle") && pc["maxBendAngle"].is_number()) {
                if (!validateRange(pc["maxBendAngle"].get<double>(), 0.0, 180.0,
                                  prefix + ".physicalConstraints.maxBendAngle", "maxBendAngle")) {
                    valid = false;
                }
            }
        }
    }
    
    // Valider appearance.color si présent
    if (j.contains("appearance")) {
        const auto& app = j["appearance"];
        if (app.is_object() && app.contains("color")) {
            if (!validateVec3(app["color"], prefix + ".appearance.color")) {
                valid = false;
            }
        }
    }
    
    return valid;
}

bool GenomeParser::validateAttachment(const json& j, int index, const Genome& partialGenome) {
    std::string prefix = "attachments[" + std::to_string(index) + "]";
    
    if (!j.is_object()) {
        addErrorMsg(prefix, "Must be an object", "Use {} with id, type, parentNode, etc.");
        return false;
    }
    
    bool valid = true;
    
    // id obligatoire
    if (!validateRequired(j, "id", prefix)) {
        addErrorMsg(prefix + ".id", "Required field missing", "Add an id string");
        valid = false;
    } else if (!j["id"].is_string()) {
        addErrorMsg(prefix + ".id", "Must be a string", "Use a text identifier");
        valid = false;
    }
    
    // type obligatoire
    if (!validateRequired(j, "type", prefix)) {
        addErrorMsg(prefix + ".type", "Required field missing", "Add type (planar, cylindrical, etc.)");
        valid = false;
    } else if (!j["type"].is_string()) {
        addErrorMsg(prefix + ".type", "Must be a string", "Use \"planar\" or \"cylindrical\"");
        valid = false;
    }
    
    // parentNode obligatoire et valide
    if (!validateRequired(j, "parentNode", prefix)) {
        addErrorMsg(prefix + ".parentNode", "Required field missing", "Add parentNode index");
        valid = false;
    } else if (!j["parentNode"].is_number_integer()) {
        addErrorMsg(prefix + ".parentNode", "Must be an integer", "Use spine node index");
        valid = false;
    } else {
        int parentNode = j["parentNode"].get<int>();
        if (parentNode < 0) {
            addErrorMsg(prefix + ".parentNode", "Must be non-negative, got " + std::to_string(parentNode),
                        "Use a valid spine node index (0 or positive)");
            valid = false;
        }
        // Vérifier que parentNode existe dans un spine (nécessite spines déjà parsés)
        // Note: validation inter-références plus complexe, on vérifie juste >= 0 ici
    }
    
    // orientation si présent
    if (j.contains("orientation")) {
        if (!validateVec3(j["orientation"], prefix + ".orientation")) {
            valid = false;
        }
    }
    
    return valid;
}

bool GenomeParser::validateCorrelatedBlock(const json& j, int index) {
    std::string prefix = "correlatedBlocks[" + std::to_string(index) + "]";
    
    if (!j.is_object()) {
        addErrorMsg(prefix, "Must be an object", "Use {} with id, members, etc.");
        return false;
    }
    
    bool valid = true;
    
    // members obligatoire et array de strings
    if (j.contains("members")) {
        if (!j["members"].is_array()) {
            addErrorMsg(prefix + ".members", "Must be an array of strings", "Use [\"spine-id\", \"organizers[0]\"]");
            valid = false;
        } else {
            const auto& members = j["members"];
            for (size_t i = 0; i < members.size(); ++i) {
                if (!members[i].is_string()) {
                    addErrorMsg(prefix + ".members[" + std::to_string(i) + "]", "Must be a string",
                                "Use element identifiers as strings");
                    valid = false;
                }
            }
        }
    }
    
    // mutationCoupling in [0, 1] si présent
    if (j.contains("mutationCoupling") && j["mutationCoupling"].is_number()) {
        if (!validateRange(j["mutationCoupling"].get<double>(), 0.0, 1.0,
                          prefix + ".mutationCoupling", "mutationCoupling")) {
            valid = false;
        }
    }
    
    return valid;
}

bool GenomeParser::validateMultiScale(const json& j) {
    if (!j.is_object()) {
        addErrorMsg("multiScale", "Must be an object", "Use {} with macro, meso, micro arrays");
        return false;
    }
    
    bool valid = true;
    
    for (const auto& level : {"macro", "meso", "micro"}) {
        if (j.contains(level)) {
            if (!j[level].is_array()) {
                addErrorMsg(std::string("multiScale.") + level, "Must be an array of strings",
                            "Use [\"element-id1\", \"element-id2\"]");
                valid = false;
            } else {
                const auto& arr = j[level];
                for (size_t i = 0; i < arr.size(); ++i) {
                    if (!arr[i].is_string()) {
                        addErrorMsg(std::string("multiScale.") + level + "[" + std::to_string(i) + "]",
                                    "Must be a string", "Use element identifiers");
                        valid = false;
                    }
                }
            }
        }
    }
    
    return valid;
}

// ========================================
// Helpers pour ajout d'erreurs
// ========================================

void GenomeParser::addError(ErrorLevel level, const std::string& field, const std::string& message, const std::string& suggestion) {
    errors_.emplace_back(level, field, message, suggestion);
}

void GenomeParser::addInfo(const std::string& field, const std::string& message) {
    addError(ErrorLevel::INFO, field, message, "");
}

void GenomeParser::addWarning(const std::string& field, const std::string& message, const std::string& suggestion) {
    addError(ErrorLevel::WARNING, field, message, suggestion);
}

void GenomeParser::addErrorMsg(const std::string& field, const std::string& message, const std::string& suggestion) {
    addError(ErrorLevel::ERROR, field, message, suggestion);
}

} // namespace PhenoLab
