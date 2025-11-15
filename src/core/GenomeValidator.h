/**
 * @file GenomeValidator.h
 * @brief Validateur de cohérence pour Genome V7 (Phase 3.3)
 */

#pragma once

#include "Genome.h"
#include "GenomeParser.h"
#include <string>
#include <vector>

namespace PhenoLab {

/**
 * @brief Résultat de validation avec rapport d'erreurs/warnings
 */
struct ValidationReport {
    std::vector<ParseError> issues;
    
    bool isValid() const {
        for (const auto& issue : issues) {
            if (issue.level == ErrorLevel::ERROR) return false;
        }
        return true;
    }
    
    bool hasErrors() const {
        for (const auto& issue : issues) {
            if (issue.level == ErrorLevel::ERROR) return true;
        }
        return false;
    }
    
    bool hasWarnings() const {
        for (const auto& issue : issues) {
            if (issue.level == ErrorLevel::WARNING) return true;
        }
        return false;
    }
    
    int errorCount() const {
        int count = 0;
        for (const auto& issue : issues) {
            if (issue.level == ErrorLevel::ERROR) count++;
        }
        return count;
    }
    
    int warningCount() const {
        int count = 0;
        for (const auto& issue : issues) {
            if (issue.level == ErrorLevel::WARNING) count++;
        }
        return count;
    }
};

/**
 * @brief Validateur de cohérence pour Genome (Phase 3.3)
 * 
 * Vérifie :
 * - Cohérence des spines (nodes en ordre, radius valides)
 * - Validité des références parentNode dans attachments
 * - Références valides dans correlatedBlocks
 * - Cohérence des contraintes physiques (rigidity + elasticity)
 * - Existence des éléments référencés dans multiScale
 */
class GenomeValidator {
public:
    /**
     * @brief Valide la cohérence d'un genome
     * @param genome Genome à valider
     * @return ValidationReport avec erreurs/warnings/infos
     */
    static ValidationReport validateGenome(const Genome& genome);
    
private:
    std::vector<ParseError> issues_;
    
    // Validation de structures
    void validateSpines(const Genome& genome);
    void validateAttachments(const Genome& genome);
    void validateOrganizers(const Genome& genome);
    void validateCorrelatedBlocks(const Genome& genome);
    void validateMultiScale(const Genome& genome);
    void validatePhysicalConstraints(const Genome& genome);
    
    // Validation de cohérence spécifique
    void validateSpineNodeOrder(const Spine& spine, int spineIndex);
    void validateAttachmentParentNode(const Attachment& att, int attIndex, const Genome& genome);
    void validateCorrelatedBlockReferences(const CorrelatedBlock& block, int blockIndex, const Genome& genome);
    void validateMultiScaleReferences(const Genome& genome);
    void validatePhysicalConstraintValues(const PhysicalConstraints& pc, const std::string& context);
    
    // Helpers
    void addError(const std::string& field, const std::string& message, const std::string& suggestion = "");
    void addWarning(const std::string& field, const std::string& message, const std::string& suggestion = "");
    void addInfo(const std::string& field, const std::string& message);
    
    // Utilitaires de recherche
    bool spineExists(const Genome& genome, const std::string& id) const;
    bool organizerExists(const Genome& genome, const std::string& id) const;
    bool attachmentExists(const Genome& genome, const std::string& id) const;
    int getSpineNodeCount(const Genome& genome, const std::string& spineId) const;
    
    ValidationReport generateReport();
};

} // namespace PhenoLab
