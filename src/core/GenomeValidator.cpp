/**
 * @file GenomeValidator.cpp
 * @brief Implémentation du validateur de cohérence Genome V7 (Phase 3.3)
 */

#include "GenomeValidator.h"
#include <algorithm>
#include <sstream>
#include <cmath>

namespace PhenoLab {

// ========================================
// API publique
// ========================================

ValidationReport GenomeValidator::validateGenome(const Genome& genome) {
    GenomeValidator validator;
    
    validator.validateSpines(genome);
    validator.validateAttachments(genome);
    validator.validateOrganizers(genome);
    validator.validateCorrelatedBlocks(genome);
    validator.validateMultiScale(genome);
    validator.validatePhysicalConstraints(genome);
    
    return validator.generateReport();
}

// ========================================
// Validation des structures
// ========================================

void GenomeValidator::validateSpines(const Genome& genome) {
    // Vérifier unicité des IDs
    std::vector<std::string> spineIds;
    for (size_t i = 0; i < genome.spines.size(); ++i) {
        const auto& spine = genome.spines[i];
        
        // Vérifier ID non vide
        if (spine.id.empty()) {
            addError("spines[" + std::to_string(i) + "].id", 
                    "Spine ID cannot be empty",
                    "Provide a unique identifier for this spine");
            continue;
        }
        
        // Vérifier unicité ID
        if (std::find(spineIds.begin(), spineIds.end(), spine.id) != spineIds.end()) {
            addError("spines[" + std::to_string(i) + "].id",
                    "Duplicate spine ID: " + spine.id,
                    "Each spine must have a unique identifier");
        } else {
            spineIds.push_back(spine.id);
        }
        
        // Valider ordre et cohérence des nodes
        validateSpineNodeOrder(spine, static_cast<int>(i));
        
        // Vérifier au moins 1 node
        if (spine.nodes.empty()) {
            addError("spines[" + std::to_string(i) + "].nodes",
                    "Spine '" + spine.id + "' has no nodes",
                    "Add at least one node to define spine geometry");
        }
        
        // Valider contraintes physiques
        validatePhysicalConstraintValues(spine.physicalConstraints, 
                                        "spines[" + std::to_string(i) + "].physicalConstraints");
    }
}

void GenomeValidator::validateSpineNodeOrder(const Spine& spine, int spineIndex) {
    std::string prefix = "spines[" + std::to_string(spineIndex) + "]";
    
    for (size_t i = 0; i < spine.nodes.size(); ++i) {
        const auto& node = spine.nodes[i];
        
        // Vérifier radius >= 0
        if (node.radius < 0.0) {
            addError(prefix + ".nodes[" + std::to_string(i) + "].radius",
                    "Negative radius: " + std::to_string(node.radius),
                    "Use radius >= 0");
        }
        
        // Warning si radius trop petit (< 0.001)
        if (node.radius > 0.0 && node.radius < 0.001) {
            addWarning(prefix + ".nodes[" + std::to_string(i) + "].radius",
                      "Very small radius: " + std::to_string(node.radius),
                      "Consider using radius >= 0.001 for visibility");
        }
        
        // Vérifier cohérence avec nodes adjacents
        if (i > 0) {
            const auto& prevNode = spine.nodes[i - 1];
            double dist = (node.pos - prevNode.pos).length();
            
            // Warning si nodes trop proches
            if (dist < 0.001) {
                addWarning(prefix + ".nodes[" + std::to_string(i) + "]",
                          "Node very close to previous node (distance: " + std::to_string(dist) + ")",
                          "Consider merging or spacing nodes further apart");
            }
            
            // Warning si radius change trop brusquement
            if (prevNode.radius > 0.0 && node.radius > 0.0) {
                double radiusRatio = std::max(node.radius, prevNode.radius) / 
                                    std::min(node.radius, prevNode.radius);
                if (radiusRatio > 5.0) {
                    addWarning(prefix + ".nodes[" + std::to_string(i) + "].radius",
                              "Abrupt radius change from " + std::to_string(prevNode.radius) + 
                              " to " + std::to_string(node.radius),
                              "Gradual radius changes look more natural");
                }
            }
        }
    }
}

void GenomeValidator::validateAttachments(const Genome& genome) {
    // Vérifier unicité des IDs
    std::vector<std::string> attIds;
    
    for (size_t i = 0; i < genome.attachments.size(); ++i) {
        const auto& att = genome.attachments[i];
        
        // Vérifier ID non vide
        if (att.id.empty()) {
            addError("attachments[" + std::to_string(i) + "].id",
                    "Attachment ID cannot be empty",
                    "Provide a unique identifier");
            continue;
        }
        
        // Vérifier unicité ID
        if (std::find(attIds.begin(), attIds.end(), att.id) != attIds.end()) {
            addError("attachments[" + std::to_string(i) + "].id",
                    "Duplicate attachment ID: " + att.id,
                    "Each attachment must have a unique identifier");
        } else {
            attIds.push_back(att.id);
        }
        
        // Valider parentNode
        validateAttachmentParentNode(att, static_cast<int>(i), genome);
        
        // Vérifier type valide
        if (att.type != "planar" && att.type != "cylindrical") {
            addWarning("attachments[" + std::to_string(i) + "].type",
                      "Unknown attachment type: " + att.type,
                      "Use 'planar' or 'cylindrical'");
        }
        
        // Vérifier size > 0
        if (att.size[0] <= 0.0 || att.size[1] <= 0.0) {
            addError("attachments[" + std::to_string(i) + "].size",
                    "Size dimensions must be positive",
                    "Use size > [0, 0]");
        }
        
        // Valider contraintes physiques
        validatePhysicalConstraintValues(att.physicalConstraints,
                                        "attachments[" + std::to_string(i) + "].physicalConstraints");
    }
}

void GenomeValidator::validateAttachmentParentNode(const Attachment& att, int attIndex, const Genome& genome) {
    std::string prefix = "attachments[" + std::to_string(attIndex) + "]";
    
    if (att.parentNode < 0) {
        addError(prefix + ".parentNode",
                "Invalid parent node index: " + std::to_string(att.parentNode),
                "ParentNode must be >= 0 and reference a valid spine node");
        return;
    }
    
    // Vérifier que parentNode existe dans au moins un spine
    bool foundValidParent = false;
    std::string availableSpines;
    
    for (const auto& spine : genome.spines) {
        int nodeCount = static_cast<int>(spine.nodes.size());
        if (att.parentNode < nodeCount) {
            foundValidParent = true;
            break;
        }
        if (!availableSpines.empty()) availableSpines += ", ";
        availableSpines += spine.id + "(" + std::to_string(nodeCount) + " nodes)";
    }
    
    if (!foundValidParent && !genome.spines.empty()) {
        addError(prefix + ".parentNode",
                "ParentNode " + std::to_string(att.parentNode) + 
                " exceeds node count in all spines",
                "Available spines: " + availableSpines);
    }
    
    if (genome.spines.empty()) {
        addError(prefix + ".parentNode",
                "Cannot validate parentNode: no spines defined",
                "Add at least one spine before creating attachments");
    }
}

void GenomeValidator::validateOrganizers(const Genome& genome) {
    // Vérifier unicité des IDs
    std::vector<std::string> orgIds;
    
    for (size_t i = 0; i < genome.organizers.size(); ++i) {
        const auto& org = genome.organizers[i];
        
        // Vérifier ID non vide
        if (org.id.empty()) {
            addError("organizers[" + std::to_string(i) + "].id",
                    "Organizer ID cannot be empty",
                    "Provide a unique identifier");
            continue;
        }
        
        // Vérifier unicité ID
        if (std::find(orgIds.begin(), orgIds.end(), org.id) != orgIds.end()) {
            addError("organizers[" + std::to_string(i) + "].id",
                    "Duplicate organizer ID: " + org.id,
                    "Each organizer must have a unique identifier");
        } else {
            orgIds.push_back(org.id);
        }
        
        // Vérifier radius > 0
        if (org.radius <= 0.0) {
            addError("organizers[" + std::to_string(i) + "].radius",
                    "Radius must be positive, got " + std::to_string(org.radius),
                    "Use radius > 0");
        }
        
        // Warning si intensity très élevée
        if (org.intensity > 10.0) {
            addWarning("organizers[" + std::to_string(i) + "].intensity",
                      "Very high intensity: " + std::to_string(org.intensity),
                      "High values may cause extreme morphological changes");
        }
    }
}

void GenomeValidator::validateCorrelatedBlocks(const Genome& genome) {
    // Vérifier unicité des IDs
    std::vector<int> blockIds;
    
    for (size_t i = 0; i < genome.correlatedBlocks.size(); ++i) {
        const auto& block = genome.correlatedBlocks[i];
        
        // Vérifier unicité ID
        if (std::find(blockIds.begin(), blockIds.end(), block.id) != blockIds.end()) {
            addError("correlatedBlocks[" + std::to_string(i) + "].id",
                    "Duplicate block ID: " + std::to_string(block.id),
                    "Each block must have a unique ID");
        } else {
            blockIds.push_back(block.id);
        }
        
        // Vérifier au moins 1 membre
        if (block.members.empty()) {
            addWarning("correlatedBlocks[" + std::to_string(i) + "].members",
                      "Empty members list",
                      "Add at least one element reference");
        }
        
        // Valider références
        validateCorrelatedBlockReferences(block, static_cast<int>(i), genome);
        
        // Vérifier mutationCoupling in [0, 1]
        if (block.mutationCoupling < 0.0 || block.mutationCoupling > 1.0) {
            addError("correlatedBlocks[" + std::to_string(i) + "].mutationCoupling",
                    "MutationCoupling must be in [0, 1], got " + std::to_string(block.mutationCoupling),
                    "Use a value between 0.0 and 1.0");
        }
    }
}

void GenomeValidator::validateCorrelatedBlockReferences(const CorrelatedBlock& block, int blockIndex, const Genome& genome) {
    std::string prefix = "correlatedBlocks[" + std::to_string(blockIndex) + "]";
    
    for (size_t i = 0; i < block.members.size(); ++i) {
        const std::string& ref = block.members[i];
        bool valid = false;
        
        // Vérifier format spine-id
        if (spineExists(genome, ref)) {
            valid = true;
        }
        // Vérifier format organizers[n]
        else if (ref.find("organizers[") == 0) {
            size_t start = ref.find('[') + 1;
            size_t end = ref.find(']');
            if (end != std::string::npos) {
                try {
                    int index = std::stoi(ref.substr(start, end - start));
                    if (index >= 0 && index < static_cast<int>(genome.organizers.size())) {
                        valid = true;
                    }
                } catch (...) {}
            }
        }
        // Vérifier format attachments[n]
        else if (ref.find("attachments[") == 0) {
            size_t start = ref.find('[') + 1;
            size_t end = ref.find(']');
            if (end != std::string::npos) {
                try {
                    int index = std::stoi(ref.substr(start, end - start));
                    if (index >= 0 && index < static_cast<int>(genome.attachments.size())) {
                        valid = true;
                    }
                } catch (...) {}
            }
        }
        
        if (!valid) {
            addError(prefix + ".members[" + std::to_string(i) + "]",
                    "Invalid reference: '" + ref + "'",
                    "Use spine ID, organizers[n], or attachments[n] format");
        }
    }
}

void GenomeValidator::validateMultiScale(const Genome& genome) {
    validateMultiScaleReferences(genome);
}

void GenomeValidator::validateMultiScaleReferences(const Genome& genome) {
    // Valider macro
    for (size_t i = 0; i < genome.multiScale.macro.size(); ++i) {
        const std::string& ref = genome.multiScale.macro[i];
        if (!spineExists(genome, ref) && 
            ref.find("organizers[") != 0 && 
            ref.find("attachments[") != 0) {
            addWarning("multiScale.macro[" + std::to_string(i) + "]",
                      "Unknown reference: '" + ref + "'",
                      "Ensure referenced element exists in genome");
        }
    }
    
    // Valider meso
    for (size_t i = 0; i < genome.multiScale.meso.size(); ++i) {
        const std::string& ref = genome.multiScale.meso[i];
        if (!spineExists(genome, ref) && 
            ref.find("organizers[") != 0 && 
            ref.find("attachments[") != 0) {
            addWarning("multiScale.meso[" + std::to_string(i) + "]",
                      "Unknown reference: '" + ref + "'",
                      "Ensure referenced element exists in genome");
        }
    }
    
    // Valider micro
    for (size_t i = 0; i < genome.multiScale.micro.size(); ++i) {
        const std::string& ref = genome.multiScale.micro[i];
        if (!spineExists(genome, ref) && 
            ref.find("organizers[") != 0 && 
            ref.find("attachments[") != 0) {
            addWarning("multiScale.micro[" + std::to_string(i) + "]",
                      "Unknown reference: '" + ref + "'",
                      "Ensure referenced element exists in genome");
        }
    }
}

void GenomeValidator::validatePhysicalConstraints(const Genome& genome) {
    // Déjà validé dans validateSpines et validateAttachments
    // Ajouter validation globale si nécessaire
}

void GenomeValidator::validatePhysicalConstraintValues(const PhysicalConstraints& pc, const std::string& context) {
    // Vérifier rigidity in [0, 1]
    if (pc.rigidity < 0.0 || pc.rigidity > 1.0) {
        addError(context + ".rigidity",
                "Rigidity must be in [0, 1], got " + std::to_string(pc.rigidity),
                "Use a value between 0.0 (flexible) and 1.0 (rigid)");
    }
    
    // Vérifier elasticity in [0, 1]
    if (pc.elasticity < 0.0 || pc.elasticity > 1.0) {
        addError(context + ".elasticity",
                "Elasticity must be in [0, 1], got " + std::to_string(pc.elasticity),
                "Use a value between 0.0 (inelastic) and 1.0 (elastic)");
    }
    
    // Warning si rigidity + elasticity > 1.5 (physiquement suspect)
    double sum = pc.rigidity + pc.elasticity;
    if (sum > 1.5) {
        addWarning(context,
                  "High combined rigidity + elasticity: " + std::to_string(sum),
                  "Consider rigidity + elasticity <= 1.5 for realistic physics");
    }
    
    // Vérifier maxBendAngle in [0, 180]
    if (pc.maxBendAngle < 0.0 || pc.maxBendAngle > 180.0) {
        addError(context + ".maxBendAngle",
                "MaxBendAngle must be in [0, 180] degrees, got " + std::to_string(pc.maxBendAngle),
                "Use an angle between 0 and 180 degrees");
    }
    
    // Vérifier breakThreshold in [0, 1] (ou > 1 pour "incassable")
    if (pc.breakThreshold < 0.0) {
        addError(context + ".breakThreshold",
                "BreakThreshold must be non-negative, got " + std::to_string(pc.breakThreshold),
                "Use >= 0 (0 = fragile, >1 = nearly unbreakable)");
    }
}

// ========================================
// Helpers
// ========================================

void GenomeValidator::addError(const std::string& field, const std::string& message, const std::string& suggestion) {
    issues_.emplace_back(ErrorLevel::ERROR, field, message, suggestion);
}

void GenomeValidator::addWarning(const std::string& field, const std::string& message, const std::string& suggestion) {
    issues_.emplace_back(ErrorLevel::WARNING, field, message, suggestion);
}

void GenomeValidator::addInfo(const std::string& field, const std::string& message) {
    issues_.emplace_back(ErrorLevel::INFO, field, message, "");
}

bool GenomeValidator::spineExists(const Genome& genome, const std::string& id) const {
    for (const auto& spine : genome.spines) {
        if (spine.id == id) return true;
    }
    return false;
}

bool GenomeValidator::organizerExists(const Genome& genome, const std::string& id) const {
    for (const auto& org : genome.organizers) {
        if (org.id == id) return true;
    }
    return false;
}

bool GenomeValidator::attachmentExists(const Genome& genome, const std::string& id) const {
    for (const auto& att : genome.attachments) {
        if (att.id == id) return true;
    }
    return false;
}

int GenomeValidator::getSpineNodeCount(const Genome& genome, const std::string& spineId) const {
    for (const auto& spine : genome.spines) {
        if (spine.id == spineId) {
            return static_cast<int>(spine.nodes.size());
        }
    }
    return 0;
}

ValidationReport GenomeValidator::generateReport() {
    ValidationReport report;
    report.issues = issues_;
    return report;
}

} // namespace PhenoLab
