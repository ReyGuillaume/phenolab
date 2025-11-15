#include <gtest/gtest.h>
#include "renderer/GLMesh.h"
#include <GLFW/glfw3.h>

// OpenGL headers (pas besoin de GLAD pour tests)
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl3.h>
#else
#include <GL/gl.h>
#endif

using namespace phenolab;

// Fixture pour initialiser contexte OpenGL pour les tests
class GLMeshTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        // Initialiser GLFW
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        // Contexte OpenGL 3.3 Core
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE); // Fenêtre invisible pour tests

        // Créer fenêtre
        window = glfwCreateWindow(800, 600, "GLMesh Test", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        glfwMakeContextCurrent(window);

        // Sur macOS, OpenGL est automatiquement disponible via le contexte GLFW
        std::cout << "OpenGL " << glGetString(GL_VERSION) << " initialized for tests" << std::endl;
    }

    static void TearDownTestSuite() {
        if (window) {
            glfwDestroyWindow(window);
            window = nullptr;
        }
        glfwTerminate();
    }

    void SetUp() override {
        // S'assurer que le contexte est actif
        glfwMakeContextCurrent(window);
    }

    static GLFWwindow* window;
};

GLFWwindow* GLMeshTest::window = nullptr;

// Test 1: Upload de buffers
TEST_F(GLMeshTest, UploadBuffers) {
    // Créer triangle simple
    std::vector<Vertex> vertices = {
        {{0.0f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.5f, 0.0f}}, // Rouge, roughness=0.5
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.0f}}, // Vert
        {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 0.0f}}  // Bleu
    };

    std::vector<uint32_t> indices = {0, 1, 2};

    GLMesh mesh;
    EXPECT_FALSE(mesh.isUploaded());
    EXPECT_EQ(mesh.getVertexCount(), 0);
    EXPECT_EQ(mesh.getIndexCount(), 0);

    // Upload
    mesh.upload(vertices, indices);

    // Vérifier upload réussi
    EXPECT_TRUE(mesh.isUploaded());
    EXPECT_EQ(mesh.getVertexCount(), 3);
    EXPECT_EQ(mesh.getIndexCount(), 3);

    // Vérifier pas d'erreur OpenGL
    GLenum error = glGetError();
    EXPECT_EQ(error, GL_NO_ERROR) << "OpenGL error after upload: 0x" << std::hex << error;
}

// Test 2: Draw call
TEST_F(GLMeshTest, DrawCall) {
    // Créer quad (2 triangles)
    std::vector<Vertex> vertices = {
        {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, {0.3f, 0.1f}},
        {{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, {0.3f, 0.1f}},
        {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, {0.3f, 0.1f}},
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, {0.3f, 0.1f}}
    };

    std::vector<uint32_t> indices = {0, 1, 2, 0, 2, 3};

    GLMesh mesh(vertices, indices);

    // Bind et draw
    mesh.bind();
    mesh.draw();
    mesh.unbind();

    // Vérifier pas d'erreur OpenGL
    GLenum error = glGetError();
    EXPECT_EQ(error, GL_NO_ERROR) << "OpenGL error after draw: 0x" << std::hex << error;
}

// Test 3: Cleanup (destructeur)
TEST_F(GLMeshTest, Cleanup) {
    GLuint vao_id = 0;
    
    {
        // Créer mesh dans scope limité
        std::vector<Vertex> vertices = {
            {{0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f, 0.5f}, {0.5f, 0.5f}}
        };
        std::vector<uint32_t> indices = {0};

        GLMesh mesh(vertices, indices);
        mesh.bind();
        
        // Récupérer VAO id pour test ultérieur
        GLint currentVAO;
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &currentVAO);
        vao_id = static_cast<GLuint>(currentVAO);
        EXPECT_NE(vao_id, 0) << "VAO should be created";
        
        mesh.unbind();
        
        // mesh va être détruit ici
    }

    // Après destruction, VAO ne doit plus être valide
    // Note: glIsVertexArray retourne GL_FALSE pour VAOs supprimés
    GLboolean isValid = glIsVertexArray(vao_id);
    EXPECT_FALSE(isValid) << "VAO should be deleted after mesh destruction";

    // Pas d'erreur OpenGL
    GLenum error = glGetError();
    EXPECT_EQ(error, GL_NO_ERROR) << "OpenGL error after cleanup: 0x" << std::hex << error;
}

// Test 4: Move semantics
TEST_F(GLMeshTest, MoveSemantics) {
    std::vector<Vertex> vertices = {
        {{0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.8f, 0.2f}}
    };
    std::vector<uint32_t> indices = {0};

    GLMesh mesh1(vertices, indices);
    EXPECT_TRUE(mesh1.isUploaded());
    EXPECT_EQ(mesh1.getVertexCount(), 1);

    // Move constructor
    GLMesh mesh2(std::move(mesh1));
    EXPECT_FALSE(mesh1.isUploaded()); // mesh1 invalidé
    EXPECT_TRUE(mesh2.isUploaded());
    EXPECT_EQ(mesh2.getVertexCount(), 1);

    // Move assignment
    GLMesh mesh3;
    mesh3 = std::move(mesh2);
    EXPECT_FALSE(mesh2.isUploaded()); // mesh2 invalidé
    EXPECT_TRUE(mesh3.isUploaded());
    EXPECT_EQ(mesh3.getVertexCount(), 1);

    GLenum error = glGetError();
    EXPECT_EQ(error, GL_NO_ERROR);
}

// Test 5: Empty data handling
TEST_F(GLMeshTest, EmptyData) {
    std::vector<Vertex> emptyVertices;
    std::vector<uint32_t> emptyIndices;

    GLMesh mesh;
    mesh.upload(emptyVertices, emptyIndices);

    // Upload de données vides ne doit pas créer de buffers
    EXPECT_FALSE(mesh.isUploaded());
    EXPECT_EQ(mesh.getVertexCount(), 0);
    EXPECT_EQ(mesh.getIndexCount(), 0);
}

// Test 6: Re-upload (update mesh)
TEST_F(GLMeshTest, ReUpload) {
    std::vector<Vertex> vertices1 = {
        {{0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.5f, 0.0f}}
    };
    std::vector<uint32_t> indices1 = {0};

    GLMesh mesh(vertices1, indices1);
    EXPECT_EQ(mesh.getVertexCount(), 1);

    // Re-upload avec plus de vertices
    std::vector<Vertex> vertices2 = {
        {{0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.5f, 0.0f}},
        {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.0f}},
        {{0.5f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 0.0f}}
    };
    std::vector<uint32_t> indices2 = {0, 1, 2};

    mesh.upload(vertices2, indices2);
    EXPECT_EQ(mesh.getVertexCount(), 3);
    EXPECT_EQ(mesh.getIndexCount(), 3);

    GLenum error = glGetError();
    EXPECT_EQ(error, GL_NO_ERROR);
}

// Test 7: Vertex attribute layout
TEST_F(GLMeshTest, VertexAttributeLayout) {
    std::vector<Vertex> vertices = {
        {{1.0f, 2.0f, 3.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f, 0.5f}, {0.8f, 0.2f}}
    };
    std::vector<uint32_t> indices = {0};

    GLMesh mesh(vertices, indices);
    mesh.bind();

    // Vérifier que les 4 vertex attributes sont activés
    GLint enabled[4];
    for (int i = 0; i < 4; i++) {
        glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &enabled[i]);
        EXPECT_EQ(enabled[i], GL_TRUE) << "Attribute " << i << " should be enabled";
    }

    // Vérifier sizes (3, 3, 3, 2)
    GLint sizes[4];
    glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_SIZE, &sizes[0]); // position
    glGetVertexAttribiv(1, GL_VERTEX_ATTRIB_ARRAY_SIZE, &sizes[1]); // normal
    glGetVertexAttribiv(2, GL_VERTEX_ATTRIB_ARRAY_SIZE, &sizes[2]); // color
    glGetVertexAttribiv(3, GL_VERTEX_ATTRIB_ARRAY_SIZE, &sizes[3]); // material

    EXPECT_EQ(sizes[0], 3) << "Position should be vec3";
    EXPECT_EQ(sizes[1], 3) << "Normal should be vec3";
    EXPECT_EQ(sizes[2], 3) << "Color should be vec3";
    EXPECT_EQ(sizes[3], 2) << "Material should be vec2";

    mesh.unbind();

    GLenum error = glGetError();
    EXPECT_EQ(error, GL_NO_ERROR);
}
