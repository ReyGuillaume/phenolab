// main.cpp - Phase 3.1: Éditeur JSON Evo-Devo
#include <iostream>
#include <exception>
#include <chrono>
#include <memory>

// Silencer les avertissements de dépréciation OpenGL sur macOS
#define GL_SILENCE_DEPRECATION

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ui/EditorPanel.h"
#include "ui/Viewport3D.h"

// Système Evo-Devo
#include "core/evo/GenomeEvoParser.h"
#include "core/evo/Embryo.h"
#include "core/evo/DeveloperEvo.h"
#include "biology/MeshGenerator.h"
#include "renderer/MeshBuilder.h"

// Callback pour gérer les erreurs GLFW
static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "PhenoLab v0.2.0 - Phase 3.1: Éditeur JSON Evo-Devo" << std::endl;

    // Configuration des callbacks d'erreur GLFW
    glfwSetErrorCallback(glfw_error_callback);

    // Initialiser GLFW
    if (!glfwInit()) {
        std::cerr << "Échec de l'initialisation de GLFW" << std::endl;
        return -1;
    }

    // Configuration du contexte OpenGL 3.3 Core Profile
    // Required for VAOs, modern shaders, and proper rendering pipeline
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required on macOS
    #endif

    // Créer la fenêtre GLFW
    const int window_width = 1280;
    const int window_height = 720;
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, 
                                          "PhenoLab - Éditeur de Génomes", 
                                          nullptr, nullptr);
    if (!window) {
        std::cerr << "Échec de la création de la fenêtre GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Définir le contexte OpenGL courant
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Activer VSync

    // Initialiser Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;  // Navigation clavier

    // Style ImGui
    ImGui::StyleColorsDark();

    // Initialiser les backends ImGui
    // GLSL 330 for OpenGL 3.3 Core Profile
    const char* glsl_version = "#version 330";
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Couleur de fond
    ImVec4 clear_color = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);

    // Créer le panel d'édition JSON
    PhenoLab::EditorPanel editorPanel;
    
    // Créer le viewport 3D
    PhenoLab::Viewport3D viewport3D;
    
    // Variables pour la barre de status (déclarées avant le callback)
    int vertexCount = 0;
    int triangleCount = 0;
    std::string parsingStatus = "Prêt - Système Evo-Devo actif";
    std::string lastGenerationError;
    
    // Variables pour le système Evo-Devo
    std::unique_ptr<phenolab::GenomeEvo> currentGenome;
    std::unique_ptr<phenolab::Embryo> currentEmbryo;
    std::unique_ptr<phenolab::DeveloperEvo> currentDeveloper;
    
    // Callback de validation
    editorPanel.setValidateCallback([&editorPanel](const std::string& jsonContent, std::string& error) -> bool {
        std::cout << "=== Validation du génome Evo-Devo ===" << std::endl;
        try {
            auto genome = phenolab::GenomeEvoParser::parseString(jsonContent);
            std::cout << "  ✓ Génome validé (id: " << genome.meta.id << ")" << std::endl;
            return true;
        } catch (const phenolab::GenomeEvoParseException& e) {
            error = std::string("Erreur de parsing: ") + e.what();
            std::cerr << "  ✗ " << error << std::endl;
            return false;
        } catch (const std::exception& e) {
            error = std::string("Erreur: ") + e.what();
            std::cerr << "  ✗ " << error << std::endl;
            return false;
        }
    });
    
    // Callback de génération d'embryon
    editorPanel.setGenerateEmbryoCallback([&editorPanel, &currentGenome, &currentEmbryo, &parsingStatus](const std::string& jsonContent) -> bool {
        std::cout << "=== Génération de l'embryon initial ===" << std::endl;
        try {
            // Parser le génome
            currentGenome = std::make_unique<phenolab::GenomeEvo>(phenolab::GenomeEvoParser::parseString(jsonContent));
            std::cout << "  ✓ Génome chargé (id: " << currentGenome->meta.id << ")" << std::endl;
            
            // Créer l'embryon initial
            currentEmbryo = std::make_unique<phenolab::Embryo>();
            currentEmbryo->initialize(*currentGenome);
            std::cout << "  ✓ Embryon initialisé avec " << currentEmbryo->getCellCount() << " cellules" << std::endl;
            
            parsingStatus = "Embryon prêt (" + std::to_string(currentEmbryo->getCellCount()) + " cellules)";
            editorPanel.setDevelopmentInfo(currentEmbryo->getCellCount(), 0, 0.0f);
            
            return true;
        } catch (const phenolab::GenomeEvoParseException& e) {
            std::string error = std::string("Erreur parsing: ") + e.what();
            editorPanel.setError(error);
            parsingStatus = "Erreur parsing";
            std::cerr << "  ✗ " << error << std::endl;
            return false;
        } catch (const std::exception& e) {
            std::string error = std::string("Erreur: ") + e.what();
            editorPanel.setError(error);
            parsingStatus = "Erreur";
            std::cerr << "  ✗ " << error << std::endl;
            return false;
        }
    });
    
    // Callback de développement
    editorPanel.setDevelopCallback([&editorPanel, &currentGenome, &currentEmbryo, &currentDeveloper, &viewport3D, &vertexCount, &triangleCount, &parsingStatus](bool stepByStep) -> bool {
        std::cout << "=== Développement Evo-Devo ===" << std::endl;
        
        if (!currentGenome || !currentEmbryo) {
            editorPanel.setError("Aucun embryon généré. Cliquez d'abord sur 'Générer Embryon'.");
            return false;
        }
        
        try {
            auto startTime = std::chrono::high_resolution_clock::now();
            
            // Créer le développeur
            currentDeveloper = std::make_unique<phenolab::DeveloperEvo>(*currentGenome);
            
            std::cout << "  Développement en cours..." << std::endl;
            
            // Développer (maxSteps basé sur le mode)
            int maxSteps = stepByStep ? 1 : 100;
            phenolab::DevelopmentResult devResult = currentDeveloper->develop(maxSteps);
            
            auto endTime = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
            
            if (!devResult.success) {
                std::string error = "Échec du développement: " + devResult.errorMessage;
                editorPanel.setError(error);
                editorPanel.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Error);
                std::cerr << "  ✗ " << error << std::endl;
                return false;
            }
            
            std::cout << "  ✓ Développement terminé: " << devResult.phenotype.vertices().size() 
                      << " vertices (" << duration.count() << " ms)" << std::endl;
            
            // Convertir en mesh et afficher
            std::vector<phenolab::Vertex> vertices;
            std::vector<uint32_t> indices;
            phenolab::MeshBuilder::convertPhenotypeToVertices(devResult.phenotype, vertices, indices);
            phenolab::BoundingBox bbox = phenolab::MeshBuilder::calculateBoundingBox(devResult.phenotype);
            
            viewport3D.setGeneratedMeshData(vertices, indices, bbox, true);
            
            vertexCount = static_cast<int>(vertices.size());
            triangleCount = static_cast<int>(indices.size() / 3);
            
            editorPanel.setDevelopmentInfo(
                devResult.finalCellCount,
                devResult.finalStep,
                static_cast<float>(duration.count())
            );
            editorPanel.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Completed);
            
            parsingStatus = "Développement réussi (" + std::to_string(vertexCount) + " vertices, " 
                          + std::to_string(triangleCount) + " triangles)";
            
            return true;
        } catch (const std::exception& e) {
            std::string error = std::string("Erreur développement: ") + e.what();
            editorPanel.setError(error);
            editorPanel.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Error);
            parsingStatus = "Erreur développement";
            std::cerr << "  ✗ " << error << std::endl;
            return false;
        }
    });
    
    // Callback d'export phenotype
    editorPanel.setExportPhenotypeCallback([&editorPanel](const std::string& filepath) -> bool {
        std::cout << "=== Export Phenotype (non implémenté) ===" << std::endl;
        // TODO: Implémenter l'export .obj/.stl/.ply (Phase 4.3)
        editorPanel.setError("Export mesh non encore implémenté (Phase 4.3)");
        return false;
    });
    
    // Callback de sauvegarde génome
    editorPanel.setSaveGenomeCallback([&editorPanel](const std::string& filepath) -> bool {
        std::cout << "=== Sauvegarde Génome (non implémenté) ===" << std::endl;
        // TODO: Implémenter la sauvegarde JSON (Phase 4.3)
        editorPanel.setError("Sauvegarde génome non encore implémentée (Phase 4.3)");
        return false;
    });

    // Variables pour le layout
    float leftPanelWidth = 0.4f; // 40% par défaut
    bool showAboutWindow = false;
    bool showControlsWindow = false;

    // Boucle de rendu principale
    std::cout << "Démarrage de la boucle de rendu..." << std::endl;
    
    while (!glfwWindowShouldClose(window)) {
        // Polling des événements
        glfwPollEvents();

        // Démarrer la frame ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Fenêtre principale plein écran
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
        ImGui::Begin("PhenoLab", nullptr, 
                     ImGuiWindowFlags_MenuBar |
                     ImGuiWindowFlags_NoTitleBar | 
                     ImGuiWindowFlags_NoResize | 
                     ImGuiWindowFlags_NoMove | 
                     ImGuiWindowFlags_NoCollapse |
                     ImGuiWindowFlags_NoBringToFrontOnFocus);
        
        // === MENU SUPERIEUR ===
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Load JSON...", "Ctrl+O")) {
                    std::cout << "Load JSON (à implémenter)" << std::endl;
                    // TODO: Ouvrir dialogue de fichier
                }
                if (ImGui::MenuItem("Save JSON...", "Ctrl+S")) {
                    std::cout << "Save JSON (à implémenter)" << std::endl;
                    // TODO: Sauvegarder le JSON actuel
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Quit", "Alt+F4")) {
                    glfwSetWindowShouldClose(window, true);
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View")) {
                if (ImGui::MenuItem("Reset Layout")) {
                    leftPanelWidth = 0.4f;
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Help")) {
                if (ImGui::MenuItem("About")) {
                    showAboutWindow = true;
                }
                if (ImGui::MenuItem("Controls")) {
                    showControlsWindow = true;
                }
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }
        
        // === LAYOUT AVEC SPLITTER ===
        const float windowWidth = ImGui::GetContentRegionAvail().x;
        const float windowHeight = ImGui::GetContentRegionAvail().y - 25; // Réserver 25px pour status bar
        const float splitterWidth = 4.0f;
        
        // Panel gauche (Éditeur JSON)
        ImGui::BeginChild("LeftPanel", ImVec2(windowWidth * leftPanelWidth - splitterWidth * 0.5f, windowHeight), true);
        editorPanel.render();
        ImGui::EndChild();
        
        // Splitter vertical redimensionnable
        ImGui::SameLine();
        ImGui::Button("##splitter", ImVec2(splitterWidth, windowHeight));
        if (ImGui::IsItemActive()) {
            float delta = ImGui::GetIO().MouseDelta.x / windowWidth;
            leftPanelWidth += delta;
            // Contraintes: 20% à 80%
            if (leftPanelWidth < 0.2f) leftPanelWidth = 0.2f;
            if (leftPanelWidth > 0.8f) leftPanelWidth = 0.8f;
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
        }
        
        // Panel droit (Viewport 3D)
        ImGui::SameLine();
        ImGui::BeginChild("RightPanel", ImVec2(0, windowHeight), true);
        
        // En-tête du viewport
        ImGui::Text("Viewport 3D");
        ImGui::SameLine(ImGui::GetContentRegionAvail().x - 80);
        ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
        ImGui::Separator();
        
        // Rendu du viewport 3D
        viewport3D.render();
        
        ImGui::EndChild();
        
        // === BARRE DE STATUS ===
        ImGui::Separator();
        ImGui::Text("Status: %s", parsingStatus.c_str());
        ImGui::SameLine(ImGui::GetWindowWidth() * 0.4f);
        ImGui::Text("Vertices: %d | Triangles: %d", vertexCount, triangleCount);
        ImGui::SameLine(ImGui::GetWindowWidth() * 0.8f);
        ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
        
        ImGui::End();
        
        // === FENETRES ABOUT ET CONTROLS ===
        if (showAboutWindow) {
            ImGui::Begin("About PhenoLab", &showAboutWindow, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::Text("PhenoLab v0.1.0");
            ImGui::Separator();
            ImGui::Text("Éditeur de génomes et générateur de créatures 3D");
            ImGui::Text("Développé avec C++, OpenGL, ImGui et GLFW");
            ImGui::Spacing();
            ImGui::Text("© 2025 PhenoLab Project");
            ImGui::End();
        }
        
        if (showControlsWindow) {
            ImGui::Begin("Controls", &showControlsWindow, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::Text("=== Viewport 3D ===");
            ImGui::BulletText("Rotation: Clic gauche + Drag");
            ImGui::BulletText("Zoom: Molette de la souris");
            ImGui::BulletText("Pan: Clic milieu + Drag ou Shift + Clic gauche");
            ImGui::Spacing();
            ImGui::Text("=== Éditeur JSON ===");
            ImGui::BulletText("Ctrl+Enter: Générer créature");
            ImGui::BulletText("Ctrl+O: Charger JSON");
            ImGui::BulletText("Ctrl+S: Sauvegarder JSON");
            ImGui::End();
        }

        // Rendu
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Swap buffers
        glfwSwapBuffers(window);
    }

    // Cleanup
    std::cout << "Nettoyage des ressources..." << std::endl;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "Application terminée proprement." << std::endl;
    return 0;
}
