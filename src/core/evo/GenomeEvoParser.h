#pragma once

#include "GenomeEvo.h"
#include <string>
#include <stdexcept>

namespace phenolab {

class GenomeEvoParseException : public std::runtime_error {
public:
    explicit GenomeEvoParseException(const std::string& message)
        : std::runtime_error(message) {}
};

class GenomeEvoParser {
public:
    // Parse from JSON file
    static GenomeEvo parseFile(const std::string& filepath);
    
    // Parse from JSON string
    static GenomeEvo parseString(const std::string& jsonString);
    
    // Parse from nlohmann::json object
    static GenomeEvo parse(const nlohmann::json& j);
    
    // Validate and return errors/warnings
    struct ValidationResult {
        bool valid;
        std::string errorMessage;
        std::vector<std::string> warnings;
    };
    
    static ValidationResult validate(const GenomeEvo& genome);

private:
    static std::string buildErrorContext(const std::string& path, const std::string& message);
};

} // namespace phenolab
