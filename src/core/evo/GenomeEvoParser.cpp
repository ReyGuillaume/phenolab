#include "GenomeEvoParser.h"
#include <fstream>
#include <sstream>

namespace phenolab {

std::string GenomeEvoParser::buildErrorContext(const std::string& path, const std::string& message) {
    return "Error at " + path + ": " + message;
}

GenomeEvo GenomeEvoParser::parseFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw GenomeEvoParseException("Failed to open file: " + filepath);
    }

    nlohmann::json j;
    try {
        file >> j;
    } catch (const nlohmann::json::parse_error& e) {
        throw GenomeEvoParseException("JSON parse error in " + filepath + ": " + e.what());
    }

    try {
        return parse(j);
    } catch (const std::exception& e) {
        throw GenomeEvoParseException("Error parsing " + filepath + ": " + e.what());
    }
}

GenomeEvo GenomeEvoParser::parseString(const std::string& jsonString) {
    nlohmann::json j;
    try {
        j = nlohmann::json::parse(jsonString);
    } catch (const nlohmann::json::parse_error& e) {
        throw GenomeEvoParseException("JSON parse error: " + std::string(e.what()));
    }

    return parse(j);
}

GenomeEvo GenomeEvoParser::parse(const nlohmann::json& j) {
    GenomeEvo genome;

    try {
        // Validate required top-level fields
        if (!j.contains("meta")) {
            throw GenomeEvoParseException("Missing required field: 'meta'");
        }
        if (!j.contains("axes")) {
            throw GenomeEvoParseException("Missing required field: 'axes'");
        }
        if (!j.contains("morphogens")) {
            throw GenomeEvoParseException("Missing required field: 'morphogens'");
        }
        if (!j.contains("organizers")) {
            throw GenomeEvoParseException("Missing required field: 'organizers'");
        }
        if (!j.contains("cellRules")) {
            throw GenomeEvoParseException("Missing required field: 'cellRules'");
        }
        if (!j.contains("mechanics")) {
            throw GenomeEvoParseException("Missing required field: 'mechanics'");
        }
        if (!j.contains("render")) {
            throw GenomeEvoParseException("Missing required field: 'render'");
        }

        // Use GenomeEvo::fromJson for actual parsing
        genome = GenomeEvo::fromJson(j);

        // Validate the parsed genome
        std::string errorMsg;
        if (!genome.validate(errorMsg)) {
            throw GenomeEvoParseException("Validation failed: " + errorMsg);
        }

    } catch (const nlohmann::json::exception& e) {
        throw GenomeEvoParseException("JSON error: " + std::string(e.what()));
    } catch (const GenomeEvoParseException&) {
        throw;  // Re-throw our own exceptions
    } catch (const std::exception& e) {
        throw GenomeEvoParseException("Unexpected error: " + std::string(e.what()));
    }

    return genome;
}

GenomeEvoParser::ValidationResult GenomeEvoParser::validate(const GenomeEvo& genome) {
    ValidationResult result;
    result.valid = genome.validate(result.errorMessage);
    result.warnings = genome.getWarnings();
    return result;
}

} // namespace phenolab
