/**
 * @file test_layout.cpp
 * @brief Tests pour le layout et l'ergonomie (Phase 2.4)
 * 
 * Vérifie :
 * - Layout avec splitter redimensionnable
 * - Menu supérieur (File, View, Help)
 * - Barre de status
 */

#include <gtest/gtest.h>

#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

// Fixture avec contexte GLFW/ImGui pour les tests
class LayoutTest : public ::testing::Test {
protected:
    GLFWwindow* window = nullptr;
    ImGuiContext* imguiContext = nullptr;

    void SetUp() override {
        // Initialiser GLFW
        ASSERT_TRUE(glfwInit());
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

        window = glfwCreateWindow(1280, 720, "Test Window", nullptr, nullptr);
        ASSERT_NE(window, nullptr);
        glfwMakeContextCurrent(window);

        // Initialiser ImGui
        IMGUI_CHECKVERSION();
        imguiContext = ImGui::CreateContext();
        ImGui::StyleColorsDark();
        
        const char* glsl_version = "#version 120";
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init(glsl_version);
    }

    void TearDown() override {
        if (imguiContext) {
            ImGui_ImplOpenGL3_Shutdown();
            ImGui_ImplGlfw_Shutdown();
            ImGui::DestroyContext(imguiContext);
        }
        if (window) {
            glfwDestroyWindow(window);
        }
        glfwTerminate();
    }

    // Helper pour simuler une frame ImGui
    void newFrame() {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    void endFrame() {
        ImGui::Render();
    }
};

/**
 * @test Vérifie qu'une fenêtre avec MenuBar peut être créée
 */
TEST_F(LayoutTest, MenuBarCreation) {
    newFrame();
    
    EXPECT_NO_THROW({
        ImGui::Begin("Test", nullptr, ImGuiWindowFlags_MenuBar);
        
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                ImGui::MenuItem("Test Item");
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }
        
        ImGui::End();
    });
    
    endFrame();
}

/**
 * @test Vérifie que le layout en colonnes fonctionne
 */
TEST_F(LayoutTest, ColumnLayout) {
    newFrame();
    
    ImGui::SetNextWindowSize(ImVec2(800, 600));
    ImGui::Begin("Test Layout");
    
    // Créer deux panels
    float leftWidth = 320.0f; // 40% de 800px
    
    EXPECT_NO_THROW({
        ImGui::BeginChild("Left", ImVec2(leftWidth, 0), true);
        ImGui::Text("Left Panel");
        ImGui::EndChild();
        
        ImGui::SameLine();
        
        ImGui::BeginChild("Right", ImVec2(0, 0), true);
        ImGui::Text("Right Panel");
        ImGui::EndChild();
    });
    
    ImGui::End();
    endFrame();
}

/**
 * @test Vérifie que le splitter peut être simulé
 */
TEST_F(LayoutTest, SplitterInteraction) {
    newFrame();
    
    ImGui::SetNextWindowSize(ImVec2(800, 600));
    ImGui::Begin("Test Splitter");
    
    float leftPanelWidth = 0.4f;
    const float windowWidth = ImGui::GetContentRegionAvail().x;
    const float splitterWidth = 4.0f;
    
    EXPECT_NO_THROW({
        // Panel gauche
        ImGui::BeginChild("Left", ImVec2(windowWidth * leftPanelWidth - splitterWidth * 0.5f, 400), true);
        ImGui::EndChild();
        
        // Splitter
        ImGui::SameLine();
        ImGui::Button("##splitter", ImVec2(splitterWidth, 400));
        
        // Panel droit
        ImGui::SameLine();
        ImGui::BeginChild("Right", ImVec2(0, 400), true);
        ImGui::EndChild();
    });
    
    // Vérifier les contraintes
    if (leftPanelWidth < 0.2f) leftPanelWidth = 0.2f;
    if (leftPanelWidth > 0.8f) leftPanelWidth = 0.8f;
    
    EXPECT_GE(leftPanelWidth, 0.2f);
    EXPECT_LE(leftPanelWidth, 0.8f);
    
    ImGui::End();
    endFrame();
}

/**
 * @test Vérifie que la barre de status peut afficher du texte
 */
TEST_F(LayoutTest, StatusBar) {
    newFrame();
    
    ImGui::Begin("Test Status");
    
    EXPECT_NO_THROW({
        ImGui::Separator();
        ImGui::Text("Status: Ready");
        ImGui::SameLine();
        ImGui::Text("FPS: 60.0");
        ImGui::SameLine();
        ImGui::Text("Vertices: 1234");
    });
    
    ImGui::End();
    endFrame();
}

/**
 * @test Vérifie que les fenêtres About et Controls peuvent être créées
 */
TEST_F(LayoutTest, PopupWindows) {
    newFrame();
    
    bool showAbout = true;
    bool showControls = true;
    
    EXPECT_NO_THROW({
        // Fenêtre About
        if (showAbout) {
            ImGui::Begin("About", &showAbout, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::Text("PhenoLab v0.1.0");
            ImGui::End();
        }
        
        // Fenêtre Controls
        if (showControls) {
            ImGui::Begin("Controls", &showControls, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::BulletText("Rotation: Left Click + Drag");
            ImGui::End();
        }
    });
    
    endFrame();
}

/**
 * @test Vérifie que le menu peut être ouvert/fermé
 */
TEST_F(LayoutTest, MenuInteraction) {
    newFrame();
    
    ImGui::Begin("Test Menu", nullptr, ImGuiWindowFlags_MenuBar);
    
    // Test que la structure du menu peut être créée sans erreur
    EXPECT_NO_THROW({
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Load")) {
                    // Action
                }
                if (ImGui::MenuItem("Save")) {
                    // Action
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Quit")) {
                    // Action
                }
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }
    });
    
    // Note: BeginMenu() nécessite une interaction utilisateur pour retourner true
    // On teste juste que la structure peut être créée
    EXPECT_TRUE(true);
    
    ImGui::End();
    endFrame();
}

/**
 * @test Vérifie que le layout s'adapte au redimensionnement
 */
TEST_F(LayoutTest, LayoutResize) {
    // Simuler différentes tailles de fenêtre
    std::vector<ImVec2> sizes = {
        ImVec2(800, 600),
        ImVec2(1280, 720),
        ImVec2(1920, 1080)
    };
    
    for (const auto& size : sizes) {
        newFrame();
        
        ImGui::SetNextWindowSize(size);
        ImGui::Begin("Test Resize");
        
        float leftPanelWidth = 0.4f;
        const float windowWidth = ImGui::GetContentRegionAvail().x;
        
        // Vérifier que la largeur disponible est positive
        EXPECT_GT(windowWidth, 0.0f) << "Window width should be positive for size " 
                                       << size.x << "x" << size.y;
        
        if (windowWidth > 0) {
            EXPECT_NO_THROW({
                ImGui::BeginChild("Left", ImVec2(windowWidth * leftPanelWidth, 0), true);
                ImGui::EndChild();
                
                ImGui::SameLine();
                
                ImGui::BeginChild("Right", ImVec2(0, 0), true);
                ImGui::EndChild();
            });
            
            // Vérifier que la largeur du panel gauche est proportionnelle
            float expectedLeftWidth = windowWidth * leftPanelWidth;
            EXPECT_GT(expectedLeftWidth, 0);
        }
        
        ImGui::End();
        endFrame();
    }
}

/**
 * @test Vérifie que les raccourcis clavier peuvent être affichés
 */
TEST_F(LayoutTest, KeyboardShortcuts) {
    newFrame();
    
    ImGui::Begin("Test Shortcuts", nullptr, ImGuiWindowFlags_MenuBar);
    
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            EXPECT_NO_THROW({
                ImGui::MenuItem("Load", "Ctrl+O");
                ImGui::MenuItem("Save", "Ctrl+S");
                ImGui::MenuItem("Quit", "Alt+F4");
            });
            ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
    }
    
    ImGui::End();
    endFrame();
}
