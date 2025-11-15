// main.cpp - Phase 2.3: Panel droit - Viewport 3D OpenGL
#include <iostream>

// Silencer les avertissements de dépréciation OpenGL sur macOS
#define GL_SILENCE_DEPRECATION

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ui/EditorPanel.h"
#include "ui/Viewport3D.h"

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

    // Configuration du contexte OpenGL 2.1 (mode Compatibility pour glBegin/glEnd)
    // Note: OpenGL Core Profile 3.3+ ne supporte pas le mode immédiat utilisé dans Viewport3D
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    // Ne pas spécifier de profil pour avoir le Compatibility Profile par défaut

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
    // GLSL 120 pour OpenGL 2.1 (Compatibility Profile)
    const char* glsl_version = "#version 120";
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Couleur de fond
    ImVec4 clear_color = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);

    // Créer le panel d'édition JSON
    PhenoLab::EditorPanel editorPanel;
    
    // Créer le viewport 3D
    PhenoLab::Viewport3D viewport3D;
    
    // Définir le callback de génération
    editorPanel.setGenerateCallback([](const std::string& jsonContent) {
        std::cout << "Génération de créature demandée!" << std::endl;
        std::cout << "JSON reçu (" << jsonContent.size() << " caractères)" << std::endl;
        // Pour l'instant, juste un placeholder - la génération sera implémentée plus tard
        return true;
    });

    // Boucle de rendu principale
    std::cout << "Démarrage de la boucle de rendu..." << std::endl;
    
    while (!glfwWindowShouldClose(window)) {
        // Polling des événements
        glfwPollEvents();

        // Démarrer la frame ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Layout en deux colonnes
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
        ImGui::Begin("PhenoLab", nullptr, 
                     ImGuiWindowFlags_NoTitleBar | 
                     ImGuiWindowFlags_NoResize | 
                     ImGuiWindowFlags_NoMove | 
                     ImGuiWindowFlags_NoCollapse |
                     ImGuiWindowFlags_NoBringToFrontOnFocus);
        
        // Diviser en deux colonnes: 40% gauche (éditeur), 60% droite (viewport)
        ImGui::Columns(2, "main_columns", true);
        static bool first_time = true;
        if (first_time) {
            ImGui::SetColumnWidth(0, ImGui::GetWindowWidth() * 0.4f);
            first_time = false;
        }
        
        // Colonne gauche: Panel d'édition JSON
        editorPanel.render();
        
        // Colonne droite: Viewport 3D
        ImGui::NextColumn();
        ImGui::BeginChild("Viewport3DPanel", ImVec2(0, 0), true);
        
        // En-tête du viewport
        ImGui::Text("Viewport 3D");
        ImGui::SameLine();
        ImGui::Text("| %.1f FPS", io.Framerate);
        ImGui::Separator();
        
        // Rendu du viewport 3D
        viewport3D.render();
        
        ImGui::EndChild();
        
        ImGui::Columns(1);
        ImGui::End();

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
