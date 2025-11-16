#pragma once

#include <memory>
#include <string>
#include <functional>
#include <vector>
#include "core/Phenotype.h"

// Forward declarations
namespace phenolab {
    class GenomeEvo;
    class Embryo;
    class DeveloperEvo;
}

namespace PhenoLab {

// Forward declarations
class EditorPanel;
class Viewport3D;

/**
 * @brief Contrôleur de simulation Evo-Devo
 * 
 * Gère le cycle complet : GenomeEvo → DeveloperEvo → Embryo → Phenotype → Rendu
 * Coordonne EditorPanel et Viewport3D, gère les états et erreurs.
 */
class SimulationController {
public:
    /**
     * @brief États de la simulation
     */
    enum class State {
        Idle,           // Aucune simulation en cours
        Loading,        // Chargement d'un génome
        Validating,     // Validation en cours
        Developing,     // Développement en cours
        Paused,         // Développement en pause
        Completed,      // Développement terminé
        Error           // Erreur durant la simulation
    };

    SimulationController();
    ~SimulationController();

    // ===== CONFIGURATION =====
    
    /**
     * @brief Connecter l'EditorPanel
     */
    void setEditorPanel(EditorPanel* panel);
    
    /**
     * @brief Connecter le Viewport3D
     */
    void setViewport3D(Viewport3D* viewport);

    // ===== CONTRÔLE DE LA SIMULATION =====
    
    /**
     * @brief Charger un génome depuis JSON
     * @param jsonContent Contenu JSON du génome
     * @return true si chargement réussi
     */
    bool loadGenome(const std::string& jsonContent);
    
    /**
     * @brief Valider le génome actuel
     * @return true si validation réussie
     */
    bool validateGenome();
    
    /**
     * @brief Générer l'embryon initial depuis le génome
     * @return true si génération réussie
     */
    bool generateEmbryo();
    
    /**
     * @brief Démarrer le développement
     * @param maxSteps Nombre maximum d'étapes (-1 = illimité)
     * @param stepByStep true pour mode pas-à-pas
     * @return true si démarrage réussi
     */
    bool startDevelopment(int maxSteps = 100, bool stepByStep = false);
    
    /**
     * @brief Exécuter une étape de développement (mode step-by-step)
     * @return true si étape réussie
     */
    bool stepDevelopment();
    
    /**
     * @brief Mettre en pause le développement
     */
    void pause();
    
    /**
     * @brief Reprendre le développement
     */
    void resume();
    
    /**
     * @brief Réinitialiser la simulation
     */
    void reset();
    
    /**
     * @brief Mettre à jour le développement automatique (appelé chaque frame)
     * @param deltaTime Temps écoulé depuis la dernière frame (secondes)
     */
    void update(float deltaTime);
    
    /**
     * @brief Définir la vitesse de développement automatique
     * @param stepsPerSecond Nombre de steps par seconde
     */
    void setDevelopmentSpeed(float stepsPerSecond);
    
    /**
     * @brief Obtenir la vitesse de développement actuelle
     */
    float getDevelopmentSpeed() const { return m_developmentSpeed; }

    // ===== ÉTAT ET INFORMATIONS =====
    
    /**
     * @brief Obtenir l'état actuel
     */
    State getState() const { return m_state; }
    
    /**
     * @brief Obtenir le message d'erreur actuel
     */
    const std::string& getErrorMessage() const { return m_errorMessage; }
    
    /**
     * @brief Vérifier si une simulation est en cours
     */
    bool isSimulating() const { 
        return m_state == State::Developing || m_state == State::Paused; 
    }
    
    /**
     * @brief Obtenir le génome actuel
     */
    const phenolab::GenomeEvo* getGenome() const { return m_currentGenome.get(); }
    
    /**
     * @brief Obtenir l'embryon actuel
     */
    const phenolab::Embryo* getEmbryo() const { return m_currentEmbryo.get(); }

    // ===== CALLBACKS =====
    
    /**
     * @brief Définir callback de changement d'état
     */
    void setStateChangeCallback(std::function<void(State)> callback) {
        m_stateChangeCallback = callback;
    }
    
    /**
     * @brief Définir callback de progression du développement
     */
    void setProgressCallback(std::function<void(int currentStep, int totalSteps)> callback) {
        m_progressCallback = callback;
    }
    
    /**
     * @brief Définir callback d'erreur
     */
    void setErrorCallback(std::function<void(const std::string&)> callback) {
        m_errorCallback = callback;
    }

    // ===== EXPORT =====
    
    /**
     * @brief Exporter le génome actuel en JSON
     * @param filePath Chemin du fichier de destination
     * @return true si export réussi
     */
    bool exportGenome(const std::string& filePath);
    
    /**
     * @brief Exporter le phénotype en mesh
     * @param filePath Chemin du fichier de destination (.obj)
     * @return true si export réussi
     */
    bool exportPhenotype(const std::string& filePath);

private:
    // ===== MÉTHODES INTERNES =====
    
    /**
     * @brief Changer l'état de la simulation
     */
    void setState(State newState);
    
    /**
     * @brief Définir un message d'erreur et passer en état Error
     */
    void setError(const std::string& message);
    
    /**
     * @brief Mettre à jour l'UI avec les informations actuelles
     */
    void updateUI();
    
    /**
     * @brief Générer le mesh à partir de l'embryon
     */
    bool generateMesh();

    // ===== MEMBRES =====
    
    // État
    State m_state;
    std::string m_errorMessage;
    
    // Composants UI
    EditorPanel* m_editorPanel;
    Viewport3D* m_viewport3D;
    
    // Données de simulation
    std::unique_ptr<phenolab::GenomeEvo> m_currentGenome;
    std::unique_ptr<phenolab::Embryo> m_currentEmbryo;
    std::unique_ptr<phenolab::DeveloperEvo> m_currentDeveloper;
    std::unique_ptr<PhenoLab::Phenotype> m_currentPhenotype;
    
    // Configuration développement
    int m_maxSteps;
    bool m_stepByStep;
    int m_currentStep;
    
    // Développement automatique progressif
    float m_developmentSpeed;        // Steps par seconde
    float m_timeSinceLastStep;       // Accumulateur de temps
    bool m_autoRunning;              // Mode automatique actif
    
    // Callbacks
    std::function<void(State)> m_stateChangeCallback;
    std::function<void(int, int)> m_progressCallback;
    std::function<void(const std::string&)> m_errorCallback;
};

} // namespace PhenoLab
