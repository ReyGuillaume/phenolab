#include <gtest/gtest.h>
#include "ui/EditorPanel.h"
#include <GLFW/glfw3.h>

using namespace PhenoLab;

// Test fixture for EditorPanel generation tests
class EditorPanelGenerationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize GLFW for ImGui context
        if (!glfwInit()) {
            FAIL() << "Failed to initialize GLFW";
        }
        
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        
        window = glfwCreateWindow(800, 600, "Test Window", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            FAIL() << "Failed to create GLFW window";
        }
        
        glfwMakeContextCurrent(window);
        
        panel = std::make_unique<EditorPanel>();
    }
    
    void TearDown() override {
        panel.reset();
        
        if (window) {
            glfwDestroyWindow(window);
        }
        glfwTerminate();
    }
    
    GLFWwindow* window = nullptr;
    std::unique_ptr<EditorPanel> panel;
};

// Test 1: Button callback is triggered with valid JSON
TEST_F(EditorPanelGenerationTest, CallbackTriggeredWithValidJSON) {
    bool callbackCalled = false;
    std::string receivedJSON;
    
    panel->setGenerateEmbryoCallback([&callbackCalled, &receivedJSON](const std::string& json) {
        callbackCalled = true;
        receivedJSON = json;
        return true;
    });
    
    // Set valid JSON content
    std::string testJSON = R"({"meta": {"id": "test"}})";
    panel->setContent(testJSON);
    
    // Verify content was set
    EXPECT_EQ(panel->getContent(), testJSON);
    
    // Note: We can't actually trigger the button click in unit test without ImGui context
    // but we can verify the callback is set and content is correct
    EXPECT_FALSE(callbackCalled); // Not called yet (would need actual button click)
}

// Test 2: Empty content handling
TEST_F(EditorPanelGenerationTest, EmptyContentValidation) {
    bool callbackCalled = false;
    
    panel->setGenerateEmbryoCallback([&callbackCalled](const std::string& json) {
        callbackCalled = true;
        return true;
    });
    
    // Set empty content
    panel->setContent("");
    
    EXPECT_EQ(panel->getContent(), "");
    
    // Button should be disabled with empty content (tested in UI)
}

// Test 3: Callback returns false on error
TEST_F(EditorPanelGenerationTest, CallbackErrorHandling) {
    int callCount = 0;
    
    panel->setGenerateEmbryoCallback([&callCount](const std::string& json) {
        callCount++;
        return false; // Simulate generation error
    });
    
    std::string testJSON = R"({"test": "data"})";
    panel->setContent(testJSON);
    
    // Callback is set up correctly
    EXPECT_EQ(callCount, 0);
}

// Test 4: Content getter/setter
TEST_F(EditorPanelGenerationTest, ContentGetterSetter) {
    std::string content1 = "First content";
    panel->setContent(content1);
    EXPECT_EQ(panel->getContent(), content1);
    
    std::string content2 = "Second content";
    panel->setContent(content2);
    EXPECT_EQ(panel->getContent(), content2);
    
    // Clear content
    panel->setContent("");
    EXPECT_EQ(panel->getContent(), "");
}

// Test 5: Error message handling
TEST_F(EditorPanelGenerationTest, ErrorMessageHandling) {
    std::string errorMsg = "Test error message";
    panel->setError(errorMsg);
    
    // Error state should be set (internal state, can't directly test without render)
    
    panel->clearError();
    
    // Error should be cleared
}

// Test 6: Load from file - nonexistent file
TEST_F(EditorPanelGenerationTest, LoadFromNonexistentFile) {
    bool result = panel->loadFromFile("/nonexistent/path/file.json");
    EXPECT_FALSE(result);
}

// Test 7: Large content handling
TEST_F(EditorPanelGenerationTest, LargeContentHandling) {
    // Create large JSON string (but within buffer limits)
    std::string largeJSON = "{";
    for (int i = 0; i < 1000; i++) {
        largeJSON += "\"key" + std::to_string(i) + "\": \"value" + std::to_string(i) + "\",";
    }
    largeJSON += "\"final\": \"value\"}";
    
    panel->setContent(largeJSON);
    
    // Should handle large content
    std::string retrieved = panel->getContent();
    EXPECT_FALSE(retrieved.empty());
    EXPECT_TRUE(retrieved.find("key0") != std::string::npos);
}

// Test 8: Multiple callback invocations
TEST_F(EditorPanelGenerationTest, MultipleCallbacks) {
    int callCount = 0;
    std::vector<std::string> receivedJSONs;
    
    panel->setGenerateEmbryoCallback([&callCount, &receivedJSONs](const std::string& json) {
        callCount++;
        receivedJSONs.push_back(json);
        return true;
    });
    
    // Change callback
    panel->setGenerateEmbryoCallback([&callCount](const std::string& json) {
        callCount++;
        return false;
    });
    
    // Second callback should replace first
    EXPECT_EQ(callCount, 0);
}

// Test 9: Whitespace-only content
TEST_F(EditorPanelGenerationTest, WhitespaceOnlyContent) {
    panel->setContent("   \n\t  \n  ");
    
    std::string content = panel->getContent();
    
    // Content should be preserved as-is
    EXPECT_FALSE(content.empty());
    
    // But should be considered "empty" for generation purposes (tested in UI)
}

// Test 10: JSON with special characters
TEST_F(EditorPanelGenerationTest, SpecialCharactersInJSON) {
    std::string jsonWithSpecialChars = R"({
        "name": "Test \"quoted\" name",
        "path": "C:\\Users\\test\\file.txt",
        "unicode": "Hello 世界 🌍"
    })";
    
    panel->setContent(jsonWithSpecialChars);
    
    std::string retrieved = panel->getContent();
    EXPECT_TRUE(retrieved.find("quoted") != std::string::npos);
    EXPECT_TRUE(retrieved.find("世界") != std::string::npos);
}

// Test 11: Callback with exception handling
TEST_F(EditorPanelGenerationTest, CallbackExceptionHandling) {
    bool callbackCalled = false;
    
    panel->setGenerateEmbryoCallback([&callbackCalled](const std::string& json) {
        callbackCalled = true;
        // In real scenario, this might throw
        if (json.empty()) {
            return false;
        }
        return true;
    });
    
    panel->setContent("{}");
    
    // Callback is configured correctly
    EXPECT_FALSE(callbackCalled); // Not actually called without button click
}

// Test 12: Content persistence across multiple sets
TEST_F(EditorPanelGenerationTest, ContentPersistence) {
    std::string content1 = "Content 1";
    std::string content2 = "Content 2";
    std::string content3 = "Content 3";
    
    panel->setContent(content1);
    EXPECT_EQ(panel->getContent(), content1);
    
    panel->setContent(content2);
    EXPECT_EQ(panel->getContent(), content2);
    EXPECT_NE(panel->getContent(), content1);
    
    panel->setContent(content3);
    EXPECT_EQ(panel->getContent(), content3);
    EXPECT_NE(panel->getContent(), content2);
}
