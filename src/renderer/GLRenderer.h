// GLRenderer.h - Phase 4.1: OpenGL renderer with GLFW
#ifndef PHENOLAB_GLRENDERER_H
#define PHENOLAB_GLRENDERER_H

#include <string>
#include <vector>
#include <memory>

// Forward declarations pour éviter includes OpenGL dans le header
struct GLFWwindow;

namespace phenolab {

// Forward declarations
struct Mesh;
class Camera;

struct RenderParams {
    int windowWidth = 1024;
    int windowHeight = 768;
    std::string windowTitle = "PhenoLab Viewer";
    bool enableWireframe = false;
    bool enableLighting = true;
};

class GLRenderer {
public:
    GLRenderer();
    ~GLRenderer();

    // Initialisation
    bool initialize(const RenderParams& params = RenderParams());
    void shutdown();

    // Chargement de mesh
    bool loadMesh(const Mesh& mesh);
    void clearMesh();

    // Boucle de rendu
    void renderLoop();
    bool shouldClose() const;

    // Accesseurs
    Camera* getCamera() { return camera_.get(); }
    GLFWwindow* getWindow() { return window_; }

private:
    void setupCallbacks();
    void processInput();
    void render();
    void compileShaders();
    void setupMeshBuffers(const Mesh& mesh);
    
    // Callbacks statiques
    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

    GLFWwindow* window_;
    RenderParams params_;
    std::unique_ptr<Camera> camera_;
    
    // OpenGL objects
    unsigned int shaderProgram_;
    unsigned int VAO_;
    unsigned int VBO_;
    unsigned int EBO_;
    unsigned int normalVBO_;
    unsigned int colorVBO_;
    
    // Mesh data
    size_t indexCount_;
    bool meshLoaded_;
    
    // Input state
    bool firstMouse_;
    double lastMouseX_;
    double lastMouseY_;
    bool mouseLeftPressed_;
    bool mouseRightPressed_;
};

} // namespace phenolab

#endif // PHENOLAB_GLRENDERER_H
