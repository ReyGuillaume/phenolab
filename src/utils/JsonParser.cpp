// JsonParser.cpp - Implementation Phase 1.2
#include "utils/JsonParser.h"
#include <sstream>
#include <algorithm>
#include <cctype>

namespace phenolab {

std::string JsonParser::trim(const std::string &str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::string JsonParser::extractValue(const std::string &jsonStr, const std::string &key) {
    std::string searchKey = "\"" + key + "\"";
    size_t pos = jsonStr.find(searchKey);
    if (pos == std::string::npos) return "";
    
    pos = jsonStr.find(':', pos);
    if (pos == std::string::npos) return "";
    
    pos++;
    size_t endPos = jsonStr.find_first_of(",}", pos);
    if (endPos == std::string::npos) return "";
    
    std::string value = jsonStr.substr(pos, endPos - pos);
    return trim(value);
}

bool JsonParser::parseFloat(const std::string &jsonStr, const std::string &key, float &outValue) {
    std::string valueStr = extractValue(jsonStr, key);
    if (valueStr.empty()) return false;
    
    try {
        outValue = std::stof(valueStr);
        return true;
    } catch (...) {
        return false;
    }
}

std::string JsonParser::findSection(const std::string &jsonStr, const std::string &sectionName) {
    std::string searchKey = "\"" + sectionName + "\"";
    size_t pos = jsonStr.find(searchKey);
    if (pos == std::string::npos) return "";
    
    pos = jsonStr.find(':', pos);
    if (pos == std::string::npos) return "";
    
    pos = jsonStr.find('{', pos);
    if (pos == std::string::npos) return "";
    
    // Trouver l'accolade fermante correspondante
    int braceCount = 1;
    size_t startPos = pos + 1;
    pos++;
    
    while (pos < jsonStr.length() && braceCount > 0) {
        if (jsonStr[pos] == '{') braceCount++;
        else if (jsonStr[pos] == '}') braceCount--;
        pos++;
    }
    
    if (braceCount != 0) return "";
    
    return jsonStr.substr(startPos, pos - startPos - 1);
}

std::vector<std::string> JsonParser::listGeneNames(const std::string &jsonStr) {
    std::vector<std::string> geneNames;
    std::string genesSection = findSection(jsonStr, "genes");
    if (genesSection.empty()) return geneNames;
    
    size_t pos = 0;
    while ((pos = genesSection.find('"', pos)) != std::string::npos) {
        pos++;
        size_t endPos = genesSection.find('"', pos);
        if (endPos == std::string::npos) break;
        
        std::string name = genesSection.substr(pos, endPos - pos);
        
        // Vérifier que c'est un nom de gène (suivi de ':' et '{')
        size_t colonPos = genesSection.find(':', endPos);
        if (colonPos != std::string::npos) {
            size_t bracePos = genesSection.find('{', colonPos);
            if (bracePos != std::string::npos && bracePos - colonPos < 10) {
                geneNames.push_back(name);
            }
        }
        
        pos = endPos + 1;
    }
    
    return geneNames;
}

std::string JsonParser::extractGeneObject(const std::string &genesSection, const std::string &geneName) {
    std::string searchKey = "\"" + geneName + "\"";
    size_t pos = genesSection.find(searchKey);
    if (pos == std::string::npos) return "";
    
    pos = genesSection.find('{', pos);
    if (pos == std::string::npos) return "";
    
    // Trouver l'accolade fermante
    int braceCount = 1;
    size_t startPos = pos;
    pos++;
    
    while (pos < genesSection.length() && braceCount > 0) {
        if (genesSection[pos] == '{') braceCount++;
        else if (genesSection[pos] == '}') braceCount--;
        pos++;
    }
    
    if (braceCount != 0) return "";
    
    return genesSection.substr(startPos, pos - startPos);
}

bool JsonParser::parseGeneObject(const std::string &jsonStr, const std::string &geneName,
                                 float &value, float &mutability, float &frequency,
                                 float &minValue, float &maxValue) {
    std::string genesSection = findSection(jsonStr, "genes");
    if (genesSection.empty()) return false;
    
    std::string geneObj = extractGeneObject(genesSection, geneName);
    if (geneObj.empty()) return false;
    
    // Parser les valeurs
    if (!parseFloat(geneObj, "value", value)) return false;
    if (!parseFloat(geneObj, "mutability", mutability)) return false;
    if (!parseFloat(geneObj, "frequency", frequency)) return false;
    if (!parseFloat(geneObj, "minValue", minValue)) return false;
    if (!parseFloat(geneObj, "maxValue", maxValue)) return false;
    
    return true;
}

} // namespace phenolab
