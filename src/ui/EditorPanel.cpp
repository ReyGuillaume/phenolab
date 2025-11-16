#include "EditorPanel.h"
#include <imgui.h>
#include <fstream>
#include <sstream>
#include <iostream>

namespace PhenoLab {

EditorPanel::EditorPanel() 
    : m_textBuffer(BUFFER_SIZE, '\0')
    , m_generateCallback(nullptr)
    , m_hasError(false)
    , m_isGenerating(false)
{
    // Charger l'exemple par défaut au démarrage
    loadDefaultExample();
}

EditorPanel::~EditorPanel() {
}

void EditorPanel::render() {
    ImGui::BeginChild("EditorPanel", ImVec2(0, 0), true);
    
    // En-tête du panel
    ImGui::Text("Éditeur de Génome JSON");
    ImGui::Separator();
    
    // Check for Ctrl+Enter keyboard shortcut
    bool shouldGenerate = false;
    ImGuiIO& io = ImGui::GetIO();
    if ((io.KeyCtrl || io.KeySuper) && ImGui::IsKeyPressed(ImGuiKey_Enter)) {
        shouldGenerate = true;
    }
    
    // Boutons d'action
    std::string content(m_textBuffer.data());
    bool isContentEmpty = content.empty() || content.find_first_not_of(" \t\n\r") == std::string::npos;
    
    // Style button with color for "Generate"
    if (!m_isGenerating) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.7f, 0.3f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.8f, 0.4f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.1f, 0.6f, 0.2f, 1.0f));
    } else {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.5f, 0.5f, 0.5f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.5f, 0.5f, 0.5f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.5f, 0.5f, 0.5f, 1.0f));
    }
    
    // Disable button if generating or empty
    ImGui::BeginDisabled(m_isGenerating || isContentEmpty);
    if (ImGui::Button("Générer Créature (Ctrl+Enter)") || shouldGenerate) {
        if (m_generateCallback && !isContentEmpty) {
            m_isGenerating = true;
            m_hasError = false;
            m_errorMessage.clear();
            
            // Validation JSON basique
            std::string validationError;
            if (!validateJSON(content, validationError)) {
                m_hasError = true;
                m_errorMessage = "Erreur de validation JSON: " + validationError;
                m_isGenerating = false;
            } else {
                // Appeler le callback
                bool success = m_generateCallback(content);
                if (!success) {
                    m_hasError = true;
                    m_errorMessage = "Erreur lors de la génération de la créature";
                }
                m_isGenerating = false;
            }
        }
    }
    ImGui::EndDisabled();
    ImGui::PopStyleColor(3);
    
    ImGui::SameLine();
    
    if (ImGui::Button("Charger Exemple")) {
        loadDefaultExample();
    }
    
    ImGui::SameLine();
    
    if (ImGui::Button("Effacer")) {
        std::fill(m_textBuffer.begin(), m_textBuffer.end(), '\0');
        clearError();
    }
    
    // Affichage des erreurs avec zone scrollable
    if (m_hasError) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.3f, 0.1f, 0.1f, 0.3f)); // Fond rouge sombre
        
        // Zone scrollable pour erreurs multiples
        if (ImGui::BeginChild("ErrorPanel", ImVec2(0, 100), true, ImGuiWindowFlags_HorizontalScrollbar)) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.4f, 0.4f, 1.0f)); // Texte rouge clair
            ImGui::TextWrapped("%s", m_errorMessage.c_str());
            ImGui::PopStyleColor();
        }
        ImGui::EndChild();
        
        ImGui::PopStyleColor();
        ImGui::Separator();
    }
    
    // État de génération avec spinner
    if (m_isGenerating) {
        ImGui::Text("Génération en cours");
        ImGui::SameLine();
        
        // Simple text-based spinner animation
        const char* spinner_chars = "|/-\\";
        static int spinner_idx = 0;
        spinner_idx = (spinner_idx + 1) % 4;
        ImGui::Text("%c", spinner_chars[spinner_idx]);
        
        ImGui::Separator();
    }
    
    // Éditeur de texte multiligne avec scroll
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]); // Police monospace si disponible
    ImGui::InputTextMultiline(
        "##jsoneditor",
        m_textBuffer.data(),
        BUFFER_SIZE,
        ImVec2(-FLT_MIN, -FLT_MIN),
        ImGuiInputTextFlags_AllowTabInput
    );
    ImGui::PopFont();
    
    ImGui::EndChild();
}

void EditorPanel::setGenerateCallback(GenerateCallback callback) {
    m_generateCallback = callback;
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

void EditorPanel::setError(const std::string& error) {
    m_hasError = true;
    m_errorMessage = error;
}

void EditorPanel::clearError() {
    m_hasError = false;
    m_errorMessage.clear();
}

bool EditorPanel::validateJSON(const std::string& json, std::string& error) {
    // Validation basique: vérifier les accolades et crochets
    if (json.empty()) {
        error = "Le JSON est vide";
        return false;
    }
    
    int braceCount = 0;
    int bracketCount = 0;
    bool inString = false;
    bool escape = false;
    
    for (size_t i = 0; i < json.size(); ++i) {
        char c = json[i];
        
        if (escape) {
            escape = false;
            continue;
        }
        
        if (c == '\\') {
            escape = true;
            continue;
        }
        
        if (c == '"') {
            inString = !inString;
            continue;
        }
        
        if (inString) {
            continue;
        }
        
        if (c == '{') braceCount++;
        else if (c == '}') braceCount--;
        else if (c == '[') bracketCount++;
        else if (c == ']') bracketCount--;
        
        if (braceCount < 0) {
            error = "Accolade fermante sans ouverture à la position " + std::to_string(i);
            return false;
        }
        if (bracketCount < 0) {
            error = "Crochet fermant sans ouverture à la position " + std::to_string(i);
            return false;
        }
    }
    
    if (braceCount != 0) {
        error = "Accolades non équilibrées (manque " + 
                std::to_string(std::abs(braceCount)) + 
                (braceCount > 0 ? " fermante(s)" : " ouvrante(s)") + ")";
        return false;
    }
    
    if (bracketCount != 0) {
        error = "Crochets non équilibrés (manque " + 
                std::to_string(std::abs(bracketCount)) + 
                (bracketCount > 0 ? " fermant(s)" : " ouvrant(s)") + ")";
        return false;
    }
    
    if (inString) {
        error = "Chaîne de caractères non fermée";
        return false;
    }
    
    return true;
}

void EditorPanel::loadDefaultExample() {
    // Essayer de charger l'exemple depuis le dossier examples
    const std::string examplePath = "examples/simple_creature_001.json";
    
    if (loadFromFile(examplePath)) {
        std::cout << "Exemple chargé depuis " << examplePath << std::endl;
        return;
    }
    
    // Si le fichier n'existe pas, charger un template minimal en dur
    // Template Evo-Devo (Phase 1.1 - Migration)
    const std::string defaultJSON = R"({
    "meta": {
        "id": "luca",
        "generation": 0
    },
    "axes": {
        "AP": {
            "source": [0, 0, 0],
            "direction": [0, 1, 0]
        },
        "DV": {
            "direction": [0, 0, 1]
        }
    },
    "morphogens": {
        "A": {
            "diffusion": 0.8,
            "decay": 0.01,
            "production": 0.0
        }
    },
    "organizers": [
        {
            "type": "source",
            "morphogen": "A",
            "pos": [0, 0.1, 0],
            "rate": 1.0,
            "radius": 0.3
        }
    ],
    "cellRules": {
        "proliferation": {
            "morphogen": "A",
            "threshold": 0.3,
            "rate": 0.02
        },
        "differentiation": [],
        "polarity": {
            "axis": "AP",
            "sensitivity": 0.8
        }
    },
    "mechanics": {
        "restLength": 0.02,
        "stiffness": 50.0,
        "damping": 0.9
    },
    "render": {
        "skinThickness": 0.02,
        "subdivisions": 12
    }
})";
    
    setContent(defaultJSON);
    clearError();
    std::cout << "Template Evo-Devo par défaut chargé" << std::endl;
}

} // namespace PhenoLab
