#include "SimulationController.h"
#include "EditorPanel.h"
#include "Viewport3D.h"
#include "core/evo/GenomeEvo.h"
#include "core/evo/GenomeEvoParser.h"
#include "core/evo/Embryo.h"
#include "core/evo/DeveloperEvo.h"
#include "core/Phenotype.h"
#include "biology/MeshGenerator.h"
#include "renderer/MeshBuilder.h"
#include "renderer/GLMesh.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>

namespace PhenoLab {

SimulationController::SimulationController()
    : m_state(State::Idle)
    , m_editorPanel(nullptr)
    , m_viewport3D(nullptr)
    , m_maxSteps(100)
    , m_stepByStep(false)
    , m_currentStep(0)
    , m_developmentSpeed(1.0f)
    , m_timeSinceLastStep(0.0f)
    , m_autoRunning(false)
{
    std::cout << "SimulationController: Initialized" << std::endl;
}

SimulationController::~SimulationController() {
    std::cout << "SimulationController: Destroyed" << std::endl;
}

// ============================================================================
// CONFIGURATION
// ============================================================================

void SimulationController::setEditorPanel(EditorPanel* panel) {
    m_editorPanel = panel;
}

void SimulationController::setViewport3D(Viewport3D* viewport) {
    m_viewport3D = viewport;
}

// ============================================================================
// CONTRÔLE DE LA SIMULATION
// ============================================================================

bool SimulationController::loadGenome(const std::string& jsonContent) {
    setState(State::Loading);
    
    try {
        // Parser le JSON
        auto genome = phenolab::GenomeEvoParser::parseString(jsonContent);
        
        // Stocker le génome
        m_currentGenome = std::make_unique<phenolab::GenomeEvo>(genome);
        
        // Réinitialiser les autres composants
        m_currentEmbryo.reset();
        m_currentDeveloper.reset();
        m_currentPhenotype.reset();
        
        setState(State::Idle);
        updateUI();
        
        std::cout << "SimulationController: Genome loaded successfully" << std::endl;
        return true;
        
    } catch (const phenolab::GenomeEvoParseException& e) {
        setError(std::string("Parsing failed: ") + e.what());
        return false;
    } catch (const std::exception& e) {
        setError(std::string("Exception during genome loading: ") + e.what());
        return false;
    }
}

bool SimulationController::validateGenome() {
    if (!m_currentGenome) {
        setError("No genome loaded");
        return false;
    }
    
    setState(State::Validating);
    
    try {
        // TODO: Implémenter validation approfondie
        // Pour l'instant, on considère que le parsing a validé
        
        setState(State::Idle);
        std::cout << "SimulationController: Genome validated" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        setError(std::string("Validation error: ") + e.what());
        return false;
    }
}

bool SimulationController::generateEmbryo() {
    if (!m_currentGenome) {
        setError("No genome loaded. Load a genome first.");
        return false;
    }
    
    try {
        // Créer l'embryon depuis le génome
        m_currentEmbryo = std::make_unique<phenolab::Embryo>(*m_currentGenome);
        m_currentStep = 0;
        
        // Mettre à jour l'UI
        if (m_editorPanel) {
            m_editorPanel->setDevelopmentInfo(
                m_currentEmbryo->getCellCount(),
                0,
                0.0f
            );
        }
        
        // Connecter l'embryon au viewport
        if (m_viewport3D) {
            m_viewport3D->setEmbryo(m_currentEmbryo.get());
        }
        
        std::cout << "SimulationController: Embryo generated with " 
                  << m_currentEmbryo->getCellCount() << " cells" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        setError(std::string("Embryo generation failed: ") + e.what());
        return false;
    }
}

bool SimulationController::startDevelopment(int maxSteps, bool stepByStep) {
    if (!m_currentEmbryo) {
        setError("No embryo generated. Generate embryo first.");
        return false;
    }
    
    m_maxSteps = maxSteps;
    m_stepByStep = stepByStep;
    m_currentStep = 0;
    m_timeSinceLastStep = 0.0f;
    
    setState(State::Developing);
    
    try {
        // Créer le developer
        m_currentDeveloper = std::make_unique<phenolab::DeveloperEvo>(*m_currentGenome);
        
        if (!m_stepByStep) {
            // Mode automatique progressif : activer l'auto-run
            m_autoRunning = true;
            std::cout << "SimulationController: Auto development started (progressive mode)" << std::endl;
        } else {
            // Mode step-by-step manuel : désactiver l'auto-run
            m_autoRunning = false;
            std::cout << "SimulationController: Step-by-step mode activated" << std::endl;
            
            // Exécuter la première étape
            if (!stepDevelopment()) {
                return false;
            }
        }
        
        return true;
        
    } catch (const std::exception& e) {
        setError(std::string("Development error: ") + e.what());
        return false;
    }
}

bool SimulationController::stepDevelopment() {
    if (!m_stepByStep) {
        setError("Not in step-by-step mode");
        return false;
    }
    
    if (!m_currentEmbryo) {
        setError("No embryo to develop");
        return false;
    }
    
    try {
        // Exécuter une étape
        m_currentEmbryo->step();
        m_currentStep++;
        
        std::cout << "  → Step " << m_currentStep << " executed, " 
                  << m_currentEmbryo->getCellCount() << " cells" << std::endl;
        
        // Mettre à jour l'UI
        if (m_editorPanel) {
            m_editorPanel->setDevelopmentInfo(
                m_currentEmbryo->getCellCount(),
                m_currentStep,
                0.0f
            );
        }
        
        // Générer le mesh à chaque étape pour visualiser la progression
        // (seulement toutes les 5 étapes pour ne pas ralentir)
        if (m_currentStep % 5 == 0 || m_currentStep == 1) {
            generateMesh();
        }
        
        // Vérifier si on a atteint le nombre max d'étapes
        if (m_currentStep >= m_maxSteps) {
            std::cout << "  → Max steps reached (" << m_maxSteps << ")" << std::endl;
            setState(State::Completed);
            if (m_editorPanel) {
                m_editorPanel->setDevelopmentState(EditorPanel::DevelopmentState::Completed);
            }
            // Générer le mesh final
            generateMesh();
        }
        // Note: En mode pas-à-pas, on ne vérifie PAS isComplete() automatiquement
        // L'utilisateur continue manuellement jusqu'à maxSteps ou fait Reset
        
        // Notifier la progression
        if (m_progressCallback) {
            m_progressCallback(m_currentStep, m_maxSteps);
        }
        
        return true;
        
    } catch (const std::exception& e) {
        setError(std::string("Step development error: ") + e.what());
        return false;
    }
}

void SimulationController::pause() {
    if (m_state == State::Developing) {
        setState(State::Paused);
        std::cout << "SimulationController: Development paused" << std::endl;
    }
}

void SimulationController::resume() {
    if (m_state == State::Paused) {
        setState(State::Developing);
        std::cout << "SimulationController: Development resumed" << std::endl;
    }
}

void SimulationController::reset() {
    m_currentEmbryo.reset();
    m_currentDeveloper.reset();
    m_currentPhenotype.reset();
    m_currentStep = 0;
    
    setState(State::Idle);
    updateUI();
    
    std::cout << "SimulationController: Simulation reset" << std::endl;
}

// ============================================================================
// EXPORT
// ============================================================================

bool SimulationController::exportGenome(const std::string& filePath) {
    if (!m_currentGenome) {
        setError("No genome to export");
        return false;
    }
    
    try {
        // TODO: Implémenter export JSON
        std::cout << "SimulationController: Genome export not yet implemented" << std::endl;
        return false;
        
    } catch (const std::exception& e) {
        setError(std::string("Genome export error: ") + e.what());
        return false;
    }
}

bool SimulationController::exportPhenotype(const std::string& filePath) {
    if (!m_currentPhenotype) {
        setError("No phenotype to export");
        return false;
    }
    
    try {
        // TODO: Implémenter export .obj
        std::cout << "SimulationController: Phenotype export not yet implemented" << std::endl;
        return false;
        
    } catch (const std::exception& e) {
        setError(std::string("Phenotype export error: ") + e.what());
        return false;
    }
}

// ============================================================================
// MÉTHODES INTERNES
// ============================================================================

void SimulationController::setState(State newState) {
    if (m_state != newState) {
        m_state = newState;
        
        // Notifier le changement d'état
        if (m_stateChangeCallback) {
            m_stateChangeCallback(m_state);
        }
        
        // Mettre à jour l'UI
        updateUI();
    }
}

void SimulationController::setError(const std::string& message) {
    m_errorMessage = message;
    setState(State::Error);
    
    std::cerr << "SimulationController ERROR: " << message << std::endl;
    
    // Notifier l'erreur
    if (m_errorCallback) {
        m_errorCallback(message);
    }
    
    // Mettre à jour l'UI
    if (m_editorPanel) {
        m_editorPanel->setError(message);
        m_editorPanel->setDevelopmentState(EditorPanel::DevelopmentState::Error);
    }
}

void SimulationController::updateUI() {
    if (!m_editorPanel) {
        return;
    }
    
    // Mettre à jour l'état dans l'EditorPanel
    switch (m_state) {
        case State::Idle:
            m_editorPanel->setDevelopmentState(EditorPanel::DevelopmentState::Idle);
            break;
        case State::Developing:
            m_editorPanel->setDevelopmentState(EditorPanel::DevelopmentState::Developing);
            break;
        case State::Paused:
            m_editorPanel->setDevelopmentState(EditorPanel::DevelopmentState::Idle);
            break;
        case State::Completed:
            m_editorPanel->setDevelopmentState(EditorPanel::DevelopmentState::Completed);
            break;
        case State::Error:
            m_editorPanel->setDevelopmentState(EditorPanel::DevelopmentState::Error);
            break;
        default:
            break;
    }
}

bool SimulationController::generateMesh() {
    if (!m_currentEmbryo || !m_currentGenome) {
        std::cerr << "SimulationController: Cannot generate mesh without embryo and genome" << std::endl;
        return false;
    }
    
    try {
        // Générer le mesh depuis l'embryon
        phenolab::MeshGenerator meshGen;
        PhenoLab::Phenotype phenotype = meshGen.generateFromEmbryo(*m_currentEmbryo, *m_currentGenome);
        
        // Stocker le phénotype
        m_currentPhenotype = std::make_unique<PhenoLab::Phenotype>(phenotype);
        
        // Convertir en format Vertex pour l'upload
        std::vector<phenolab::Vertex> vertices;
        vertices.reserve(phenotype.vertices().size());
        
        for (size_t i = 0; i < phenotype.vertices().size(); ++i) {
            phenolab::Vertex v;
            
            // Position
            v.position[0] = static_cast<float>(phenotype.vertices()[i].x);
            v.position[1] = static_cast<float>(phenotype.vertices()[i].y);
            v.position[2] = static_cast<float>(phenotype.vertices()[i].z);
            
            // Normal (ou valeur par défaut)
            if (i < phenotype.normals().size()) {
                v.normal[0] = static_cast<float>(phenotype.normals()[i].x);
                v.normal[1] = static_cast<float>(phenotype.normals()[i].y);
                v.normal[2] = static_cast<float>(phenotype.normals()[i].z);
            } else {
                v.normal[0] = 0.0f;
                v.normal[1] = 1.0f;
                v.normal[2] = 0.0f;
            }
            
            // Couleur (ou valeur par défaut)
            if (i < phenotype.colors().size()) {
                v.color[0] = static_cast<float>(phenotype.colors()[i].r);
                v.color[1] = static_cast<float>(phenotype.colors()[i].g);
                v.color[2] = static_cast<float>(phenotype.colors()[i].b);
            } else {
                v.color[0] = 0.8f;
                v.color[1] = 0.8f;
                v.color[2] = 0.8f;
            }
            
            // Matériau (ou valeurs par défaut)
            if (i < phenotype.roughness().size()) {
                v.material[0] = static_cast<float>(phenotype.roughness()[i]);
            } else {
                v.material[0] = 0.5f;  // roughness par défaut
            }
            
            if (i < phenotype.metallic().size()) {
                v.material[1] = static_cast<float>(phenotype.metallic()[i]);
            } else {
                v.material[1] = 0.0f;  // metallic par défaut
            }
            
            vertices.push_back(v);
        }
        
        // Calculer bounding box depuis les vertices
        phenolab::BoundingBox bbox;
        if (!phenotype.vertices().empty()) {
            bbox.minX = bbox.maxX = static_cast<float>(phenotype.vertices()[0].x);
            bbox.minY = bbox.maxY = static_cast<float>(phenotype.vertices()[0].y);
            bbox.minZ = bbox.maxZ = static_cast<float>(phenotype.vertices()[0].z);
            
            for (const auto& v : phenotype.vertices()) {
                bbox.minX = std::min(bbox.minX, static_cast<float>(v.x));
                bbox.maxX = std::max(bbox.maxX, static_cast<float>(v.x));
                bbox.minY = std::min(bbox.minY, static_cast<float>(v.y));
                bbox.maxY = std::max(bbox.maxY, static_cast<float>(v.y));
                bbox.minZ = std::min(bbox.minZ, static_cast<float>(v.z));
                bbox.maxZ = std::max(bbox.maxZ, static_cast<float>(v.z));
            }
        }
        
        // Uploader vers le viewport
        if (m_viewport3D) {
            m_viewport3D->setGeneratedMeshData(
                vertices,
                phenotype.indices(),
                bbox,
                true  // auto-frame
            );
        }
        
        std::cout << "SimulationController: Mesh generated successfully (" 
                  << vertices.size() << " vertices, " 
                  << phenotype.indices().size() / 3 << " triangles)" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "SimulationController: Mesh generation error: " << e.what() << std::endl;
        return false;
    }
}

// ============================================================================
// DÉVELOPPEMENT AUTOMATIQUE PROGRESSIF
// ============================================================================

void SimulationController::update(float deltaTime) {
    // Ne rien faire si pas en mode automatique ou pas en développement
    if (!m_autoRunning || m_state != State::Developing) {
        return;
    }
    
    // Accumuler le temps
    m_timeSinceLastStep += deltaTime;
    
    // Calculer l'intervalle entre steps
    float stepInterval = (m_developmentSpeed > 0.0f) ? (1.0f / m_developmentSpeed) : 1.0f;
    
    // Exécuter des steps si assez de temps s'est écoulé
    while (m_timeSinceLastStep >= stepInterval && m_autoRunning) {
        m_timeSinceLastStep -= stepInterval;
        
        // Exécuter un step
        if (!stepDevelopment()) {
            // Développement terminé ou erreur
            m_autoRunning = false;
            break;
        }
        
        // Générer le mesh tous les 5 steps pour feedback visuel
        if (m_currentStep % 5 == 0) {
            generateMesh();
        }
    }
}

void SimulationController::setDevelopmentSpeed(float stepsPerSecond) {
    m_developmentSpeed = std::max(0.1f, std::min(stepsPerSecond, 100.0f));
}

} // namespace PhenoLab
