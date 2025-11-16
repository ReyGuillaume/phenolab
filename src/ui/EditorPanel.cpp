#include "EditorPanel.h"
#include "core/evo/GenomeEvoParser.h"
#include <imgui.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <nlohmann/json.hpp>

namespace PhenoLab {

EditorPanel::EditorPanel() 
    : m_textBuffer(BUFFER_SIZE, '\0')
    , m_validateCallback(nullptr)
    , m_generateEmbryoCallback(nullptr)
    , m_developCallback(nullptr)
    , m_exportPhenotypeCallback(nullptr)
    , m_saveGenomeCallback(nullptr)
    , m_hasError(false)
    , m_errorLine(-1)
    , m_autoValidate(true)
    , m_lastValidationTime(0.0f)
    , m_developmentState(DevelopmentState::Idle)
    , m_currentCellCount(0)
    , m_currentDevelopmentStep(0)
    , m_lastComputeTime(0.0f)
    , m_simulationSpeed(10.0f)
    , m_maxDevelopmentSteps(100)
    , m_stepByStepMode(false)
    , m_historyPlaybackIndex(-1)
{
    // Charger l'exemple par défaut au démarrage
    loadExample("luca_evo");
}

EditorPanel::~EditorPanel() {
}

void EditorPanel::render() {
    ImGui::BeginChild("EditorPanel", ImVec2(0, 0), true);
    
    // En-tête
    ImGui::Text("Éditeur Génome Evo-Devo");
    ImGui::Separator();
    
    // Barre d'outils
    renderToolbar();
    
    ImGui::Separator();
    
    // Panel d'erreurs si nécessaire
    if (m_hasError) {
        renderErrorPanel();
        ImGui::Separator();
    }
    
    // Informations de développement si actif
    if (m_developmentState != DevelopmentState::Idle && m_developmentState != DevelopmentState::Error) {
        renderDevelopmentInfo();
        ImGui::Separator();
    }
    
    // Contrôles de simulation
    if (m_developmentState == DevelopmentState::Developing || 
        m_developmentState == DevelopmentState::Paused ||
        m_developmentState == DevelopmentState::Completed) {
        renderSimulationControls();
        ImGui::Separator();
    }
    
    // Éditeur JSON avec numérotation
    renderEditor();
    
    ImGui::EndChild();
}

void EditorPanel::renderToolbar() {
    // Ligne 1: Exemples et fichiers
    if (ImGui::Button("📂 Charger Exemple")) {
        ImGui::OpenPopup("ExampleMenu");
    }
    renderExampleMenu();
    
    ImGui::SameLine();
    if (ImGui::Button("💾 Sauver Génome")) {
        if (m_saveGenomeCallback) {
            // TODO: Dialogue de sauvegarde de fichier
            m_saveGenomeCallback("genome_export.json");
        }
    }
    
    ImGui::SameLine();
    if (ImGui::Button("📤 Exporter Mesh")) {
        if (m_exportPhenotypeCallback) {
            // TODO: Dialogue d'export de mesh
            m_exportPhenotypeCallback("phenotype_export.obj");
        }
    }
    
    ImGui::SameLine();
    if (ImGui::Button("🗑️ Effacer")) {
        std::fill(m_textBuffer.begin(), m_textBuffer.end(), '\0');
        clearError();
    }
    
    // Ligne 2: Actions de développement
    ImGui::BeginDisabled(m_developmentState == DevelopmentState::Developing);
    
    if (ImGui::Button("✓ Valider Génome")) {
        std::string error;
        int errorLine;
        std::string content(m_textBuffer.data());
        
        if (validateJSON(content, error, errorLine)) {
            if (validateEvoDevo(content, error, errorLine)) {
                clearError();
                ImGui::OpenPopup("ValidationSuccess");
            } else {
                setError(error, errorLine);
            }
        } else {
            setError(error, errorLine);
        }
    }
    
    ImGui::EndDisabled();
    
    ImGui::SameLine();
    
    ImGui::BeginDisabled(m_developmentState != DevelopmentState::Idle);
    
    if (ImGui::Button("🧬 Générer Embryon")) {
        if (m_generateEmbryoCallback) {
            std::string content(m_textBuffer.data());
            m_developmentState = DevelopmentState::Generating;
            bool success = m_generateEmbryoCallback(content);
            if (success) {
                m_developmentState = DevelopmentState::Idle;
                clearError();
            } else {
                m_developmentState = DevelopmentState::Error;
            }
        }
    }
    
    ImGui::EndDisabled();
    
    ImGui::SameLine();
    
    ImGui::BeginDisabled(m_developmentState != DevelopmentState::Idle && 
                        m_developmentState != DevelopmentState::Completed);
    
    if (ImGui::Button("🚀 Développer")) {
        if (m_developCallback) {
            m_developmentState = DevelopmentState::Developing;
            m_stepByStepMode = false;
            bool success = m_developCallback(false);
            if (!success) {
                m_developmentState = DevelopmentState::Error;
            }
        }
    }
    
    ImGui::EndDisabled();
    
    ImGui::SameLine();
    
    ImGui::BeginDisabled(m_developmentState != DevelopmentState::Idle);
    
    if (ImGui::Button("🔬 Pas-à-pas")) {
        if (m_developCallback) {
            m_developmentState = DevelopmentState::Developing;
            m_stepByStepMode = true;
            bool success = m_developCallback(true);
            if (!success) {
                m_developmentState = DevelopmentState::Error;
            }
        }
    }
    
    ImGui::EndDisabled();
    
    // Option de validation automatique
    ImGui::SameLine();
    ImGui::Checkbox("Validation temps réel", &m_autoValidate);
    
    // Popup de succès de validation
    if (ImGui::BeginPopup("ValidationSuccess")) {
        ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.3f, 1.0f), "✓ Génome valide!");
        ImGui::Text("Structure Evo-Devo correcte.");
        if (ImGui::Button("OK")) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

void EditorPanel::renderEditor() {
    // Calculer les dimensions disponibles
    ImVec2 availSize = ImGui::GetContentRegionAvail();
    float lineNumberWidth = 60.0f;
    
    ImGui::BeginChild("EditorContainer", availSize, false, ImGuiWindowFlags_HorizontalScrollbar);
    
    // Zone de numérotation des lignes (simulée - ImGui ne supporte pas nativement)
    ImGui::BeginChild("LineNumbers", ImVec2(lineNumberWidth, 0), true);
    
    std::string content(m_textBuffer.data());
    int lineCount = 1;
    for (char c : content) {
        if (c == '\n') lineCount++;
    }
    
    for (int i = 1; i <= lineCount && i <= 1000; ++i) {
        if (i == m_errorLine) {
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "%4d", i);
        } else {
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "%4d", i);
        }
    }
    
    ImGui::EndChild();
    
    ImGui::SameLine();
    
    // Éditeur de texte principal
    ImGui::BeginChild("TextEditor", ImVec2(0, 0), true);
    
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]); // Police monospace
    bool textChanged = ImGui::InputTextMultiline(
        "##jsoneditor",
        m_textBuffer.data(),
        BUFFER_SIZE,
        ImVec2(-FLT_MIN, -FLT_MIN),
        ImGuiInputTextFlags_AllowTabInput
    );
    ImGui::PopFont();
    
    // Validation en temps réel (avec throttling)
    if (textChanged && m_autoValidate) {
        float currentTime = ImGui::GetTime();
        if (currentTime - m_lastValidationTime > 0.5f) { // Valider toutes les 0.5s
            m_lastValidationTime = currentTime;
            std::string validationError;
            int errorLine;
            std::string textContent(m_textBuffer.data());
            
            if (!validateJSON(textContent, validationError, errorLine)) {
                setError(validationError, errorLine);
            } else if (!validateEvoDevo(textContent, validationError, errorLine)) {
                setError(validationError, errorLine);
            } else {
                clearError();
            }
        }
    }
    
    ImGui::EndChild();
    ImGui::EndChild();
}

void EditorPanel::renderErrorPanel() {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.3f, 0.1f, 0.1f, 0.3f));
    
    if (ImGui::BeginChild("ErrorPanel", ImVec2(0, 120), true, ImGuiWindowFlags_HorizontalScrollbar)) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.4f, 0.4f, 1.0f));
        
        if (m_errorLine >= 0) {
            ImGui::Text("Erreur ligne %d:", m_errorLine);
        } else {
            ImGui::Text("Erreur:");
        }
        
        ImGui::TextWrapped("%s", m_errorMessage.c_str());
        ImGui::PopStyleColor();
    }
    ImGui::EndChild();
    
    ImGui::PopStyleColor();
}

void EditorPanel::renderDevelopmentInfo() {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.1f, 0.2f, 0.3f, 0.3f));
    
    if (ImGui::BeginChild("DevInfo", ImVec2(0, 80), true)) {
        ImGui::Text("📊 Développement:");
        
        ImGui::Columns(3, nullptr, false);
        
        ImGui::Text("Cellules: %d", m_currentCellCount);
        ImGui::NextColumn();
        
        ImGui::Text("Étape: %d / %d", m_currentDevelopmentStep, m_maxDevelopmentSteps);
        ImGui::NextColumn();
        
        ImGui::Text("Temps calcul: %.2f ms", m_lastComputeTime);
        ImGui::NextColumn();
        
        ImGui::Columns(1);
        
        // État du développement
        const char* stateText = "Inconnu";
        ImVec4 stateColor = ImVec4(1, 1, 1, 1);
        
        switch (m_developmentState) {
            case DevelopmentState::Idle:
                stateText = "En attente";
                stateColor = ImVec4(0.7f, 0.7f, 0.7f, 1.0f);
                break;
            case DevelopmentState::Validating:
                stateText = "Validation...";
                stateColor = ImVec4(1.0f, 1.0f, 0.3f, 1.0f);
                break;
            case DevelopmentState::Generating:
                stateText = "Génération embryon...";
                stateColor = ImVec4(0.3f, 0.8f, 1.0f, 1.0f);
                break;
            case DevelopmentState::Developing:
                stateText = "Développement en cours...";
                stateColor = ImVec4(0.3f, 1.0f, 0.3f, 1.0f);
                break;
            case DevelopmentState::Paused:
                stateText = "En pause";
                stateColor = ImVec4(1.0f, 0.8f, 0.3f, 1.0f);
                break;
            case DevelopmentState::Completed:
                stateText = "Terminé ✓";
                stateColor = ImVec4(0.3f, 1.0f, 0.3f, 1.0f);
                break;
            case DevelopmentState::Error:
                stateText = "Erreur";
                stateColor = ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
                break;
        }
        
        ImGui::TextColored(stateColor, "État: %s", stateText);
    }
    ImGui::EndChild();
    
    ImGui::PopStyleColor();
}

void EditorPanel::renderSimulationControls() {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.15f, 0.15f, 0.2f, 0.3f));
    
    if (ImGui::BeginChild("SimControls", ImVec2(0, 100), true)) {
        ImGui::Text("🎮 Contrôles Simulation:");
        
        // Boutons Play/Pause/Reset
        if (m_developmentState == DevelopmentState::Paused) {
            if (ImGui::Button("▶️ Reprendre")) {
                m_developmentState = DevelopmentState::Developing;
                if (m_developCallback) {
                    m_developCallback(m_stepByStepMode);
                }
            }
        } else if (m_developmentState == DevelopmentState::Developing) {
            if (ImGui::Button("⏸️ Pause")) {
                m_developmentState = DevelopmentState::Paused;
            }
        }
        
        ImGui::SameLine();
        
        if (ImGui::Button("🔄 Reset")) {
            m_developmentState = DevelopmentState::Idle;
            m_currentCellCount = 0;
            m_currentDevelopmentStep = 0;
            m_cellCountHistory.clear();
            m_historyPlaybackIndex = -1;
        }
        
        ImGui::SameLine();
        
        // Vitesse de simulation
        ImGui::SetNextItemWidth(150);
        ImGui::SliderFloat("Vitesse (steps/sec)", &m_simulationSpeed, 0.1f, 100.0f, "%.1f", ImGuiSliderFlags_Logarithmic);
        
        // Steps max
        ImGui::SetNextItemWidth(150);
        ImGui::InputInt("Steps max", &m_maxDevelopmentSteps, 10, 100);
        if (m_maxDevelopmentSteps < 1) m_maxDevelopmentSteps = 1;
        
        // Slider d'historique (si disponible)
        if (!m_cellCountHistory.empty()) {
            ImGui::Text("Navigation historique:");
            ImGui::SetNextItemWidth(-FLT_MIN);
            int historySize = static_cast<int>(m_cellCountHistory.size());
            if (ImGui::SliderInt("##history", &m_historyPlaybackIndex, 0, historySize - 1)) {
                // TODO: Callback pour afficher l'état à cet index
            }
        }
    }
    ImGui::EndChild();
    
    ImGui::PopStyleColor();
}

void EditorPanel::renderExampleMenu() {
    if (ImGui::BeginPopup("ExampleMenu")) {
        ImGui::Text("Exemples Evo-Devo:");
        ImGui::Separator();
        
        if (ImGui::MenuItem("LUCA (simple)")) {
            loadExample("luca");
        }
        if (ImGui::MenuItem("LUCA Evo (complet)")) {
            loadExample("luca_evo");
        }
        if (ImGui::MenuItem("Template minimal")) {
            loadExample("minimal");
        }
        
        ImGui::EndPopup();
    }
}

void EditorPanel::setValidateCallback(ValidateCallback callback) {
    m_validateCallback = callback;
}

void EditorPanel::setGenerateEmbryoCallback(GenerateEmbryoCallback callback) {
    m_generateEmbryoCallback = callback;
}

void EditorPanel::setDevelopCallback(DevelopCallback callback) {
    m_developCallback = callback;
}

void EditorPanel::setExportPhenotypeCallback(ExportPhenotypeCallback callback) {
    m_exportPhenotypeCallback = callback;
}

void EditorPanel::setSaveGenomeCallback(SaveGenomeCallback callback) {
    m_saveGenomeCallback = callback;
}

const std::string& EditorPanel::getContent() const {
    static std::string content;
    content = std::string(m_textBuffer.data());
    return content;
}

void EditorPanel::setContent(const std::string& content) {
    std::fill(m_textBuffer.begin(), m_textBuffer.end(), '\0');
    size_t copySize = std::min(content.size(), BUFFER_SIZE - 1);
    std::copy(content.begin(), content.begin() + copySize, m_textBuffer.begin());
}

bool EditorPanel::loadFromFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        setError("Impossible d'ouvrir le fichier: " + filepath);
        return false;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    
    if (content.size() >= BUFFER_SIZE) {
        setError("Le fichier est trop grand (max " + std::to_string(BUFFER_SIZE) + " caractères)");
        return false;
    }
    
    setContent(content);
    clearError();
    
    std::cout << "Fichier chargé: " << filepath << std::endl;
    return true;
}

void EditorPanel::setError(const std::string& error, int line) {
    m_hasError = true;
    m_errorMessage = error;
    m_errorLine = line;
}

void EditorPanel::clearError() {
    m_hasError = false;
    m_errorMessage.clear();
    m_errorLine = -1;
}

void EditorPanel::setDevelopmentInfo(int cellCount, int step, float computeTime) {
    m_currentCellCount = cellCount;
    m_currentDevelopmentStep = step;
    m_lastComputeTime = computeTime;
    
    // Mettre à jour l'historique
    if (m_cellCountHistory.empty() || m_cellCountHistory.back() != cellCount) {
        m_cellCountHistory.push_back(cellCount);
        m_historyPlaybackIndex = static_cast<int>(m_cellCountHistory.size()) - 1;
    }
}

void EditorPanel::setDevelopmentState(DevelopmentState state) {
    m_developmentState = state;
}

bool EditorPanel::validateJSON(const std::string& json, std::string& error, int& errorLine) {
    errorLine = -1;
    
    // Validation basique: vérifier les accolades et crochets
    if (json.empty()) {
        error = "Le JSON est vide";
        errorLine = 1;
        return false;
    }
    
    // Essayer de parser avec nlohmann::json pour validation
    try {
        auto parsed = nlohmann::json::parse(json);
        return true;
    } catch (const nlohmann::json::parse_error& e) {
        error = std::string("Erreur de parsing JSON: ") + e.what();
        // Essayer d'extraire le numéro de ligne de l'erreur
        std::string what = e.what();
        size_t pos = what.find("line ");
        if (pos != std::string::npos) {
            try {
                errorLine = std::stoi(what.substr(pos + 5));
            } catch (...) {
                errorLine = -1;
            }
        }
        return false;
    }
}

bool EditorPanel::validateEvoDevo(const std::string& json, std::string& error, int& errorLine) {
    errorLine = -1;
    
    // Utiliser le parser GenomeEvo pour valider la structure
    try {
        auto genome = phenolab::GenomeEvoParser::parseString(json);
        
        // Si on a un callback de validation externe, l'utiliser
        if (m_validateCallback) {
            return m_validateCallback(json, error);
        }
        
        return true;
    } catch (const phenolab::GenomeEvoParseException& e) {
        error = std::string("Erreur structure Evo-Devo: ") + e.what();
        // TODO: Extraire le numéro de ligne si disponible dans l'exception
        return false;
    } catch (const std::exception& e) {
        error = std::string("Erreur de validation: ") + e.what();
        return false;
    }
}

void EditorPanel::loadExample(const std::string& exampleName) {
    std::string filepath;
    
    if (exampleName == "luca") {
        filepath = "examples/luca.json";
    } else if (exampleName == "luca_evo") {
        filepath = "examples/luca_evo.json";
    } else if (exampleName == "minimal") {
        // Template minimal en dur
        const std::string minimalJSON = R"({
    "meta": {
        "id": "minimal",
        "generation": 0
    },
    "axes": {
        "AP": {
            "source": [0, 0, 0],
            "direction": [0, 1, 0]
        }
    },
    "morphogens": {
        "A": {
            "diffusion": 0.5,
            "decay": 0.01,
            "production": 0.0
        }
    },
    "organizers": [
        {
            "type": "source",
            "morphogen": "A",
            "pos": [0, 0, 0],
            "rate": 1.0,
            "radius": 0.2
        }
    ],
    "cellRules": {
        "proliferation": {
            "morphogen": "A",
            "threshold": 0.3,
            "rate": 0.01
        },
        "differentiation": [],
        "polarity": {
            "axis": "AP",
            "sensitivity": 1.0
        }
    },
    "mechanics": {
        "restLength": 0.02,
        "stiffness": 50.0,
        "damping": 0.9
    },
    "render": {
        "skinThickness": 0.02,
        "subdivisions": 10
    }
})";
        setContent(minimalJSON);
        clearError();
        std::cout << "Template minimal chargé" << std::endl;
        return;
    }
    
    if (loadFromFile(filepath)) {
        std::cout << "Exemple chargé: " << exampleName << std::endl;
    } else {
        // Fallback sur template minimal
        std::cout << "Impossible de charger " << filepath << ", chargement du template minimal" << std::endl;
        loadExample("minimal");
    }
}

} // namespace PhenoLab
