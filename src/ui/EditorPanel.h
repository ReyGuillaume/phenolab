#pragma once

#include <string>
#include <vector>
#include <functional>

namespace PhenoLab {

/**
 * @brief Panel d'édition JSON pour le génome
 * 
 * Fournit un éditeur de texte multiligne avec:
 * - Buffer redimensionnable pour édition JSON
 * - Bouton "Générer" pour parser et générer la créature
 * - Bouton "Charger exemple" pour templates
 * - Validation JSON basique
 * - Affichage des erreurs de parsing
 */
class EditorPanel {
public:
    /**
     * @brief Callback appelé quand l'utilisateur clique sur "Générer"
     * @param jsonContent Le contenu JSON à parser
     * @return true si le parsing a réussi, false sinon
     */
    using GenerateCallback = std::function<bool(const std::string& jsonContent)>;

    EditorPanel();
    ~EditorPanel();

    /**
     * @brief Afficher le panel dans ImGui
     */
    void render();

    /**
     * @brief Définir le callback de génération
     */
    void setGenerateCallback(GenerateCallback callback);

    /**
     * @brief Obtenir le contenu actuel de l'éditeur
     */
    const std::string& getContent() const;

    /**
     * @brief Définir le contenu de l'éditeur
     */
    void setContent(const std::string& content);

    /**
     * @brief Charger un fichier JSON dans l'éditeur
     * @return true si le chargement a réussi
     */
    bool loadFromFile(const std::string& filepath);

    /**
     * @brief Afficher un message d'erreur
     */
    void setError(const std::string& error);

    /**
     * @brief Effacer le message d'erreur
     */
    void clearError();

private:
    /**
     * @brief Validation basique de la syntaxe JSON
     * @return true si le JSON semble valide
     */
    bool validateJSON(const std::string& json, std::string& error);

    /**
     * @brief Charger l'exemple par défaut
     */
    void loadDefaultExample();

    // Buffer pour l'éditeur de texte (taille fixe pour ImGui)
    static constexpr size_t BUFFER_SIZE = 65536; // 64KB
    std::vector<char> m_textBuffer;
    
    // Callback de génération
    GenerateCallback m_generateCallback;
    
    // Message d'erreur
    std::string m_errorMessage;
    bool m_hasError;
    
    // État de génération
    bool m_isGenerating;
};

} // namespace PhenoLab
