// test_window.cpp - Tests Phase 2.1
#include <gtest/gtest.h>
#include <GLFW/glfw3.h>
#include <imgui.h>

// Test: GLFW s'initialise correctement
TEST(Phase2_1, GLFWInitialization) {
    EXPECT_TRUE(glfwInit());
    glfwTerminate();
}

// Test: Création de fenêtre GLFW
TEST(Phase2_1, WindowCreation) {
    ASSERT_TRUE(glfwInit());
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Test", nullptr, nullptr);
    EXPECT_NE(window, nullptr);
    
    if (window) {
        glfwMakeContextCurrent(window);
        
        // Vérifier que le contexte OpenGL est actif
        EXPECT_NE(glfwGetCurrentContext(), nullptr);
        
        glfwDestroyWindow(window);
    }
    
    glfwTerminate();
}

// Test: ImGui s'initialise correctement
TEST(Phase2_1, ImGuiInitialization) {
    ASSERT_TRUE(glfwInit());
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Test ImGui", nullptr, nullptr);
    ASSERT_NE(window, nullptr);
    
    glfwMakeContextCurrent(window);
    
    // Initialiser ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    EXPECT_NE(ImGui::GetCurrentContext(), nullptr);
    
    // Cleanup
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
}

// Test: Vérifier la version GLFW
TEST(Phase2_1, GLFWVersion) {
    const char* version = glfwGetVersionString();
    EXPECT_NE(version, nullptr);
    EXPECT_TRUE(strlen(version) > 0);
    std::cout << "GLFW Version: " << version << std::endl;
}

// Test: Vérifier la version ImGui
TEST(Phase2_1, ImGuiVersion) {
    const char* version = ImGui::GetVersion();
    EXPECT_NE(version, nullptr);
    EXPECT_TRUE(strlen(version) > 0);
    std::cout << "ImGui Version: " << version << std::endl;
}
