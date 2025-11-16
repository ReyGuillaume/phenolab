// main.cpp - Phase 1.1: Nettoyage de l'ancien système
#include <iostream>
#include <exception>
#include <chrono>

// Silencer les avertissements de dépréciation OpenGL sur macOS
#define GL_SILENCE_DEPRECATION

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ui/EditorPanel.h"
#include "ui/Viewport3D.h"

// Pipeline includes - DÉSACTIVÉ pour migration Evo-Devo
// #include "core/GenomeParser.h"  // Ancien système supprimé
// #include "core/GenomeValidator.h"  // Ancien système supprimé
// #include "developer/SimpleDeveloper.h"  // Ancien système supprimé
#include "renderer/MeshBuilder.h"

// Callback pour gérer les erreurs GLFW
static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "PhenoLab v0.1.0 - Phase 2.1: Environnement graphique" << std::endl;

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
    std::string parsingStatus = "Prêt";
    std::string lastGenerationError;
    
    // Définir le callback de génération (DÉSACTIVÉ pour migration Evo-Devo)
    editorPanel.setGenerateCallback([&editorPanel, &viewport3D, &vertexCount, &triangleCount, &parsingStatus, &lastGenerationError](const std::string& jsonContent) {
        std::cout << "=== Génération de créature désactivée (migration Evo-Devo) ===" << std::endl;
        
        lastGenerationError = "Système de génération temporairement désactivé.\nMigration vers système Evo-Devo en cours (Phase 1.1).\n\nL'ancien système (Genome/Spine/Attachment) a été retiré.\nLe nouveau système sera implémenté dans les prochaines phases.";
        parsingStatus = "Migration en cours";
        editorPanel.setError(lastGenerationError);
        
        return false;
        
        /* ANCIEN CODE DÉSACTIVÉ - À REMPLACER PAR SYSTÈME EVO-DEVO
        std::cout << "=== Génération de créature demandée ===" << std::endl;
        std::cout << "JSON reçu (" << jsonContent.size() << " caractères)" << std::endl;
        
        try {
            // Phase 1: Parse JSON → Genome
            parsingStatus = "Parsing JSON...";
            std::cout << "Phase 1: Parsing JSON..." << std::endl;
            
            PhenoLab::ParseResult parseResult = PhenoLab::GenomeParser::parseFromJSON(jsonContent);
            
            if (!parseResult.isValid()) {
                // Build error message from parse errors
                std::string errorMsg = "Erreurs de parsing JSON:\n";
                for (const auto& error : parseResult.errors) {
                    errorMsg += "  [" + error.field + "] " + error.message;
                    if (!error.suggestion.empty()) {
                        errorMsg += " (Suggestion: " + error.suggestion + ")";
                    }
                    errorMsg += "\n";
                }
                lastGenerationError = errorMsg;
                parsingStatus = "Erreur de parsing";
                editorPanel.setError(errorMsg);
                std::cerr << errorMsg << std::endl;
                return false;
            }
            
            PhenoLab::Genome genome = parseResult.genome.value();
            std::cout << "  ✓ Genome parsé avec succès (id: " << genome.meta.id << ")" << std::endl;
            
            // Phase 2: Validate Genome
            parsingStatus = "Validating genome...";
            std::cout << "Phase 2: Validating genome..." << std::endl;
            
            PhenoLab::ValidationReport validation = PhenoLab::GenomeValidator::validateGenome(genome);
            
            if (!validation.isValid()) {
                // Build error message from validation issues
                std::string errorMsg = "Erreurs de validation du génome:\n";
                
                // Show errors first
                for (const auto& issue : validation.issues) {
                    if (issue.level == PhenoLab::ErrorLevel::ERROR) {
                        errorMsg += "  [ERREUR] [" + issue.field + "] " + issue.message;
                        if (!issue.suggestion.empty()) {
                            errorMsg += " (Suggestion: " + issue.suggestion + ")";
                        }
                        errorMsg += "\n";
                    }
                }
                
                // Show warnings
                for (const auto& issue : validation.issues) {
                    if (issue.level == PhenoLab::ErrorLevel::WARNING) {
                        errorMsg += "  [AVERTISSEMENT] [" + issue.field + "] " + issue.message;
                        if (!issue.suggestion.empty()) {
                            errorMsg += " (Suggestion: " + issue.suggestion + ")";
                        }
                        errorMsg += "\n";
                    }
                }
                
                lastGenerationError = errorMsg;
                parsingStatus = "Erreur de validation";
                editorPanel.setError(errorMsg);
                std::cerr << errorMsg << std::endl;
                return false;
            }
            
            std::cout << "  ✓ Genome validé avec succès" << std::endl;
            
            // Show warnings if any
            bool hasWarnings = false;
            for (const auto& issue : validation.issues) {
                if (issue.level == PhenoLab::ErrorLevel::WARNING) {
                    if (!hasWarnings) {
                        std::cout << "  ⚠ Avertissements:" << std::endl;
                        hasWarnings = true;
                    }
                    std::cout << "    - [" << issue.field << "] " << issue.message << std::endl;
                }
            }
            
            // Phase 3: Develop Phenotype
            parsingStatus = "Developing phenotype...";
            std::cout << "Phase 3: Developing phenotype..." << std::endl;
            
            auto startTime = std::chrono::high_resolution_clock::now();
            
            PhenoLab::SimpleDeveloper developer;
            PhenoLab::Phenotype phenotype = developer.develop(genome);
            
            auto endTime = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
            
            std::cout << "  ✓ Phenotype généré: " << phenotype.vertexCount() 
                      << " vertices, " << phenotype.triangleCount() << " triangles" 
                      << " (" << duration.count() << " ms)" << std::endl;
            
            // Phase 4: Prepare mesh data (without OpenGL upload)
            parsingStatus = "Building mesh...";
            std::cout << "Phase 4: Converting phenotype to mesh data..." << std::endl;
            
            auto meshStartTime = std::chrono::high_resolution_clock::now();
            std::vector<phenolab::Vertex> vertices;
            std::vector<uint32_t> indices;
            phenolab::MeshBuilder::convertPhenotypeToVertices(phenotype, vertices, indices);
            phenolab::BoundingBox bbox = phenolab::MeshBuilder::calculateBoundingBox(phenotype);
            auto meshEndTime = std::chrono::high_resolution_clock::now();
            auto meshDuration = std::chrono::duration_cast<std::chrono::milliseconds>(meshEndTime - meshStartTime);
            
            // Log statistics manually since we're not calling buildFromPhenotype
            std::cout << "MeshBuilder: Mesh statistics:" << std::endl;
            std::cout << "  - Vertices: " << vertices.size() << std::endl;
            std::cout << "  - Triangles: " << indices.size() / 3 << std::endl;
            std::cout << "  - Indices: " << indices.size() << std::endl;
            
            std::cout << "  ✓ Mesh data prepared (" << meshDuration.count() << " ms)" << std::endl;
            
            // Phase 5: Update viewport with mesh data (will upload in render context)
            parsingStatus = "Updating viewport...";
            std::cout << "Phase 5: Sending mesh data to viewport..." << std::endl;
            viewport3D.setGeneratedMeshData(vertices, indices, bbox, true);
            std::cout << "  ✓ Viewport will upload mesh on next render" << std::endl;
            
            // Update stats
            vertexCount = phenotype.vertexCount();
            triangleCount = phenotype.triangleCount();
            
            parsingStatus = "Génération réussie! (" + std::to_string(vertexCount) + " vertices, " 
                          + std::to_string(triangleCount) + " triangles, " 
                          + std::to_string(duration.count() + meshDuration.count()) + " ms)";
            std::cout << "=== Génération terminée avec succès ===" << std::endl;
            
            return true;
            
        } catch (const nlohmann::json::exception& e) {
            // JSON parsing exception (syntax error)
            lastGenerationError = std::string("Erreur de syntaxe JSON: ") + e.what();
            parsingStatus = "Erreur de syntaxe JSON";
            editorPanel.setError(lastGenerationError);
            std::cerr << "JSON syntax error: " << e.what() << std::endl;
            return false;
        } catch (const std::exception& e) {
            // Other exceptions
            lastGenerationError = std::string("Exception: ") + e.what();
            parsingStatus = "Erreur: " + lastGenerationError;
            editorPanel.setError(lastGenerationError);
            std::cerr << "Erreur lors de la génération: " << e.what() << std::endl;
            return false;
        }
        FIN ANCIEN CODE DÉSACTIVÉ */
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
