#pragma once

#include <string>
#include <vector>
#include <functional>
#include <memory>

namespace phenolab {
    class GenomeEvo;
    class Embryo;
}

namespace PhenoLab {

/**
 * @brief Panel d'édition JSON Evo-Devo
 * 
 * Éditeur JSON avancé pour le système Evo-Devo avec:
 * - Éditeur de texte avec numérotation de lignes
 * - Validation JSON en temps réel
 * - Validation structure Evo-Devo
 * - Highlight des erreurs sur ligne spécifique
 * - Boutons de contrôle: Charger exemple, Valider, Générer, Développer, etc.
 * - Affichage d'informations de développement
 * - Panel de contrôle de simulation (pause/play/reset/vitesse)
 * - Export mesh et génome
 */
class EditorPanel {
public:
    // Callbacks pour les différentes actions
    using ValidateCallback = std::function<bool(const std::string& jsonContent, std::string& error)>;
    using GenerateEmbryoCallback = std::function<bool(const std::string& jsonContent)>;
    using DevelopCallback = std::function<bool(bool stepByStep)>;
    using ExportPhenotypeCallback = std::function<bool(const std::string& filepath)>;
    using SaveGenomeCallback = std::function<bool(const std::string& filepath)>;
    
    // États du développement
    enum class DevelopmentState {
        Idle,           // Pas de développement en cours
        Validating,     // Validation du génome
        Generating,     // Génération de l'embryon initial
        Developing,     // Développement en cours
        Paused,         // Développement en pause
        Completed,      // Développement terminé
        Error           // Erreur durant le développement
    };

    EditorPanel();
    ~EditorPanel();

    /**
     * @brief Afficher le panel dans ImGui
     */
    void render();

    /**
     * @brief Définir les callbacks
     */
    void setValidateCallback(ValidateCallback callback);
    void setGenerateEmbryoCallback(GenerateEmbryoCallback callback);
    void setDevelopCallback(DevelopCallback callback);
    void setExportPhenotypeCallback(ExportPhenotypeCallback callback);
    void setSaveGenomeCallback(SaveGenomeCallback callback);

    /**
     * @brief Obtenir/définir le contenu de l'éditeur
     */
    const std::string& getContent() const;
    void setContent(const std::string& content);

    /**
     * @brief Charger un fichier JSON dans l'éditeur
     */
    bool loadFromFile(const std::string& filepath);

    /**
     * @brief Afficher un message d'erreur avec ligne optionnelle
     */
    void setError(const std::string& error, int line = -1);
    void clearError();

    /**
     * @brief Mettre à jour les informations de développement
     */
    void setDevelopmentInfo(int cellCount, int step, float computeTime);
    
    /**
     * @brief Mettre à jour l'état du développement
     */
    void setDevelopmentState(DevelopmentState state);
    DevelopmentState getDevelopmentState() const { return m_developmentState; }
    
    /**
     * @brief Obtenir la vitesse de simulation (steps/sec)
     */
    float getSimulationSpeed() const { return m_simulationSpeed; }
    
    /**
     * @brief Définir le contrôleur de simulation (pour vitesse temps-réel)
     */
    void setSimulationController(class SimulationController* controller) { m_simulationController = controller; }

private:
    /**
     * @brief Rendu des différentes sections de l'UI
     */
    void renderToolbar();
    void renderEditor();
    void renderErrorPanel();
    void renderDevelopmentInfo();
    void renderSimulationControls();
    
    /**
     * @brief Validation JSON et Evo-Devo
     */
    bool validateJSON(const std::string& json, std::string& error, int& errorLine);
    bool validateEvoDevo(const std::string& json, std::string& error, int& errorLine);
    
    /**
     * @brief Charger des exemples
     */
    void loadExample(const std::string& exampleName);
    void renderExampleMenu();

    // Buffer pour l'éditeur de texte
    static constexpr size_t BUFFER_SIZE = 131072; // 128KB pour génomes plus complexes
    std::vector<char> m_textBuffer;
    
    // Callbacks
    ValidateCallback m_validateCallback;
    GenerateEmbryoCallback m_generateEmbryoCallback;
    DevelopCallback m_developCallback;
    ExportPhenotypeCallback m_exportPhenotypeCallback;
    SaveGenomeCallback m_saveGenomeCallback;
    
    // État de l'éditeur
    std::string m_errorMessage;
    int m_errorLine;
    bool m_hasError;
    bool m_autoValidate;  // Validation en temps réel
    float m_lastValidationTime;
    bool m_isLoading;     // Flag pour éviter validation pendant chargement
    
    // État du développement
    DevelopmentState m_developmentState;
    int m_currentCellCount;
    int m_currentDevelopmentStep;
    float m_lastComputeTime;
    
    // Contrôles de simulation
    float m_simulationSpeed;  // steps/sec
    int m_maxDevelopmentSteps;
    bool m_stepByStepMode;
    
    // Historique (pour slider de navigation)
    std::vector<int> m_cellCountHistory;
    int m_historyPlaybackIndex;
    
    // Référence au contrôleur de simulation (pour vitesse temps-réel)
    class SimulationController* m_simulationController;
};

} // namespace PhenoLab
