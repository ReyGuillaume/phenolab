// main.cpp - Phase 2.1: Initialisation de l'environnement graphique
#include <iostream>

// Silencer les avertissements de dépréciation OpenGL sur macOS
#define GL_SILENCE_DEPRECATION

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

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
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    #ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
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
    const char* glsl_version = "#version 330";
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Couleur de fond
    ImVec4 clear_color = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);

    // Boucle de rendu principale
    std::cout << "Démarrage de la boucle de rendu..." << std::endl;
    
    while (!glfwWindowShouldClose(window)) {
        // Polling des événements
        glfwPollEvents();

        // Démarrer la frame ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Fenêtre de démonstration ImGui (pour tester)
        ImGui::ShowDemoWindow();

        // Afficher une fenêtre de bienvenue
        ImGui::Begin("PhenoLab - Phase 2.1");
        ImGui::Text("Environnement graphique initialisé avec succès!");
        ImGui::Separator();
        ImGui::Text("GLFW: %s", glfwGetVersionString());
        ImGui::Text("ImGui: %s", ImGui::GetVersion());
        ImGui::Text("Application moyenne %.3f ms/frame (%.1f FPS)", 
                    1000.0f / io.Framerate, io.Framerate);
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
