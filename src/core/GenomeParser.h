/**
 * @file GenomeParser.h
 * @brief Parser et validateur pour Genome V7 JSON (Phase 3.2)
 */

#pragma once

#include "Genome.h"
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <optional>

namespace PhenoLab {

/**
 * @brief Niveau de sévérité d'une erreur de validation
 */
enum class ErrorLevel {
    INFO,
    WARNING,
    ERROR
};

/**
 * @brief Erreur ou avertissement de parsing/validation
 */
struct ParseError {
    ErrorLevel level;
    std::string field;      // Chemin JSON du champ (ex: "spines[0].nodes[2].radius")
    std::string message;    // Description du problème
    std::string suggestion; // Suggestion de correction (optionnel)
    
    ParseError(ErrorLevel lvl, const std::string& fld, const std::string& msg, const std::string& sug = "")
        : level(lvl), field(fld), message(msg), suggestion(sug) {}
};

/**
 * @brief Résultat du parsing avec genome ou erreurs
 */
struct ParseResult {
    std::optional<Genome> genome;
    std::vector<ParseError> errors;
    
    bool isValid() const { 
        // Valide si genome présent et aucune erreur ERROR
        if (!genome.has_value()) return false;
        for (const auto& err : errors) {
            if (err.level == ErrorLevel::ERROR) return false;
        }
        return true;
    }
    
    bool hasErrors() const {
        for (const auto& err : errors) {
            if (err.level == ErrorLevel::ERROR) return true;
        }
        return false;
    }
    
    bool hasWarnings() const {
        for (const auto& err : errors) {
            if (err.level == ErrorLevel::WARNING) return true;
        }
        return false;
    }
};

/**
 * @brief Parser JSON → Genome avec validation stricte (Phase 3.2)
 */
class GenomeParser {
public:
    /**
     * @brief Parse un JSON string en Genome avec validation
     * @param jsonString JSON à parser
     * @return ParseResult avec genome valide ou erreurs
     */
    static ParseResult parseFromJSON(const std::string& jsonString);
    
    /**
     * @brief Parse un nlohmann::json object en Genome avec validation
     * @param j JSON object à parser
     * @return ParseResult avec genome valide ou erreurs
     */
    static ParseResult parseFromJSON(const nlohmann::json& j);
    
private:
    std::vector<ParseError> errors_;
    
    // Validation de ranges numériques
    bool validateProbability(double value, const std::string& field);
    bool validatePositive(double value, const std::string& field, const std::string& name = "value");
    bool validateNonNegative(double value, const std::string& field, const std::string& name = "value");
    bool validateRange(double value, double min, double max, const std::string& field, const std::string& name = "value");
    
    // Validation de champs obligatoires
    bool validateRequired(const nlohmann::json& j, const std::string& field, const std::string& parent = "");
    
    // Validation de structures
    bool validateVec3(const nlohmann::json& j, const std::string& field);
    bool validateMeta(const nlohmann::json& j);
    bool validateEvolution(const nlohmann::json& j);
    bool validateGlobalGradients(const nlohmann::json& j);
    bool validateOrganizer(const nlohmann::json& j, int index);
    bool validateSpine(const nlohmann::json& j, int index);
    bool validateAttachment(const nlohmann::json& j, int index, const Genome& partialGenome);
    bool validateCorrelatedBlock(const nlohmann::json& j, int index);
    bool validateMultiScale(const nlohmann::json& j);
    
    // Parse avec validation
    ParseResult parseInternal(const nlohmann::json& j);
    
    // Helpers
    void addError(ErrorLevel level, const std::string& field, const std::string& message, const std::string& suggestion = "");
    void addInfo(const std::string& field, const std::string& message);
    void addWarning(const std::string& field, const std::string& message, const std::string& suggestion = "");
    void addErrorMsg(const std::string& field, const std::string& message, const std::string& suggestion = "");
};

} // namespace PhenoLab
