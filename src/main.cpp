// main.cpp - Phase 3.3: Pipeline interactif avec SimulationController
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
#include "ui/SimulationController.h"
#include "core/evo/GenomeEvoParser.h"  // Pour GenomeEvoParseException
#include "core/evo/Embryo.h"          // Pour Embryo::getCellCount()

// Callback pour gérer les erreurs GLFW
static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "PhenoLab v0.3.0 - Phase 3.3: Pipeline interactif UI" << std::endl;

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
    
    // Créer le contrôleur de simulation (Phase 3.3)
    PhenoLab::SimulationController simController;
    simController.setEditorPanel(&editorPanel);
    simController.setViewport3D(&viewport3D);
    
    // Variables pour la barre de status
    std::string parsingStatus = "Prêt - Système Evo-Devo actif";
    
    // ===== CONFIGURATION DES CALLBACKS =====
    
    // Callback de validation
    editorPanel.setValidateCallback([&simController](const std::string& jsonContent, std::string& error) -> bool {
        std::cout << "=== Validation du génome Evo-Devo ===" << std::endl;
        
        // Utiliser SimulationController pour charger et valider
        if (!simController.loadGenome(jsonContent)) {
            error = simController.getErrorMessage();
            return false;
        }
        
        if (!simController.validateGenome()) {
            error = simController.getErrorMessage();
            return false;
        }
        
        std::cout << "  ✓ Génome validé avec succès" << std::endl;
        return true;
    });
    
        
    // Callback de génération d'embryon
    editorPanel.setGenerateEmbryoCallback([&simController, &parsingStatus](const std::string& jsonContent) -> bool {
        std::cout << "=== Génération de l'embryon ===" << std::endl;
        
        // Charger le génome si pas déjà fait
        if (!simController.getGenome()) {
            if (!simController.loadGenome(jsonContent)) {
                parsingStatus = "Erreur chargement génome";
                return false;
            }
        }
        
        // Générer l'embryon
        if (!simController.generateEmbryo()) {
            parsingStatus = "Erreur génération embryon";
            return false;
        }
        
        int cellCount = simController.getEmbryo() ? simController.getEmbryo()->getCellCount() : 0;
        parsingStatus = "Embryon prêt (" + std::to_string(cellCount) + " cellules)";
        std::cout << "  ✓ Embryon généré avec " << cellCount << " cellules" << std::endl;
        
        return true;
    });
    
    // Callback de développement
    editorPanel.setDevelopCallback([&simController, &parsingStatus](bool stepByStep) -> bool {
        std::cout << "=== Développement Evo-Devo ===" << std::endl;
        std::cout << "État actuel: " << static_cast<int>(simController.getState()) << std::endl;
        
        if (stepByStep) {
            // Mode pas-à-pas : vérifier si déjà initialisé
            if (simController.getState() == PhenoLab::SimulationController::State::Idle ||
                simController.getState() == PhenoLab::SimulationController::State::Completed) {
                // Première fois : initialiser le mode pas-à-pas
                std::cout << "  → Initialisation du mode pas-à-pas" << std::endl;
                if (!simController.startDevelopment(100, true)) {
                    parsingStatus = "Erreur initialisation pas-à-pas";
                    return false;
                }
                std::cout << "  ✓ Mode pas-à-pas initialisé (première étape exécutée)" << std::endl;
            } else {
                // Déjà initialisé : exécuter une étape supplémentaire
                std::cout << "  → Exécution d'une étape supplémentaire" << std::endl;
                if (!simController.stepDevelopment()) {
                    parsingStatus = "Erreur développement pas-à-pas";
                    return false;
                }
                std::cout << "  ✓ Étape de développement exécutée" << std::endl;
            }
            
            std::cout << "État après: " << static_cast<int>(simController.getState()) << std::endl;
            parsingStatus = "Développement en cours (pas-à-pas)";
            return true;
        } else {
            // Développement complet
            if (!simController.startDevelopment(100, false)) {
                parsingStatus = "Erreur développement";
                return false;
            }
            
            // Mettre à jour les statistiques
            // Note: SimulationController met déjà à jour l'EditorPanel via updateUI()
            parsingStatus = "Développement réussi";
            std::cout << "  ✓ Développement terminé avec succès" << std::endl;
            
            return true;
        }
    });
    
    // Callback d'export phenotype
    editorPanel.setExportPhenotypeCallback([&simController](const std::string& filepath) -> bool {
        std::cout << "=== Export Phenotype ===" << std::endl;
        return simController.exportPhenotype(filepath);
    });
    
    // Callback de sauvegarde génome
    editorPanel.setSaveGenomeCallback([&simController](const std::string& filepath) -> bool {
        std::cout << "=== Sauvegarde Génome ===" << std::endl;
        return simController.exportGenome(filepath);
    });
    
    // Connecter l'EditorPanel au contrôleur pour les mises à jour de vitesse
    editorPanel.setSimulationController(&simController);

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
        
        // Mise à jour du développement automatique progressif
        simController.update(ImGui::GetIO().DeltaTime);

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
        
        // Contrôles de caméra (compact)
        if (ImGui::Button("🎯 Centrer")) {
            viewport3D.frameMesh();
        }
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), 
                          "🖱️ Left-drag: Rotate | Wheel: Zoom | Right-drag: Pan");
        ImGui::Separator();
        
        // Rendu du viewport 3D
        viewport3D.render();
        
        ImGui::EndChild();
        
        // === BARRE DE STATUS ===
        ImGui::Separator();
        ImGui::Text("Status: %s", parsingStatus.c_str());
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
