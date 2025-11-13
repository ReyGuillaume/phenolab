#ifndef PHENOLAB_JSONPARSER_H
#define PHENOLAB_JSONPARSER_H

#include <string>
#include <unordered_map>
#include <vector>

namespace phenolab {

/**
 * @brief Parser JSON simple pour le génome
 */
class JsonParser {
public:
    /**
     * @brief Parse une valeur float depuis JSON
     */
    static bool parseFloat(const std::string &jsonStr, const std::string &key, float &outValue);
    
    /**
     * @brief Parse un objet gene depuis JSON
     */
    static bool parseGeneObject(const std::string &jsonStr, const std::string &geneName, 
                                float &value, float &mutability, float &frequency, 
                                float &minValue, float &maxValue);
    
    /**
     * @brief Trouve une section dans le JSON (genes, mutationRate, etc.)
     */
    static std::string findSection(const std::string &jsonStr, const std::string &sectionName);
    
    /**
     * @brief Liste tous les noms de gènes dans la section "genes"
     */
    static std::vector<std::string> listGeneNames(const std::string &jsonStr);
    
    /**
     * @brief Extrait un objet gene complet depuis la section genes
     */
    static std::string extractGeneObject(const std::string &genesSection, const std::string &geneName);
    
private:
    static std::string trim(const std::string &str);
    static std::string extractValue(const std::string &jsonStr, const std::string &key);
};

} // namespace phenolab

#endif // PHENOLAB_JSONPARSER_H
