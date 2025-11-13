// GLRenderer.cpp - Phase 4.2: OpenGL renderer with ImGui
#include "renderer/GLRenderer.h"
#include "renderer/Camera.h"
#include "renderer/GenomeEditor.h"
#include "renderer/MeshExporter.h"

// ImGui
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

// Includes OpenGL/GLFW
#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #include <OpenGL/gl3.h>
#else
    #include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <iostream>
#include <cstring>

namespace phenolab {

namespace {
    // Vertex shader source
    const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec3 aNormal;
        layout (location = 2) in vec3 aColor;
        
        out vec3 FragPos;
        out vec3 Normal;
        out vec3 Color;
        
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        
        void main() {
            FragPos = vec3(model * vec4(aPos, 1.0));
            Normal = mat3(transpose(inverse(model))) * aNormal;
            Color = aColor;
            gl_Position = projection * view * vec4(FragPos, 1.0);
        }
    )";
    
    // Fragment shader source
    const char* fragmentShaderSource = R"(
        #version 330 core
        out vec4 FragColor;
        
        in vec3 FragPos;
        in vec3 Normal;
        in vec3 Color;
        
        uniform vec3 lightPos;
        uniform vec3 viewPos;
        uniform bool enableLighting;
        
        void main() {
            if (!enableLighting) {
                FragColor = vec4(Color, 1.0);
                return;
            }
            
            // Ambient
            float ambientStrength = 0.3;
            vec3 ambient = ambientStrength * Color;
            
            // Diffuse
            vec3 norm = normalize(Normal);
            vec3 lightDir = normalize(lightPos - FragPos);
            float diff = max(dot(norm, lightDir), 0.0);
            vec3 diffuse = diff * Color;
            
            // Specular
            float specularStrength = 0.5;
            vec3 viewDir = normalize(viewPos - FragPos);
            vec3 reflectDir = reflect(-lightDir, norm);
            float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
            vec3 specular = specularStrength * spec * vec3(1.0);
            
            vec3 result = ambient + diffuse + specular;
            FragColor = vec4(result, 1.0);
        }
    )";
}

GLRenderer::GLRenderer()
    : window_(nullptr)
    , camera_(std::make_unique<Camera>())
    , editor_(nullptr)
    , shaderProgram_(0)
    , VAO_(0)
    , VBO_(0)
    , EBO_(0)
    , normalVBO_(0)
    , colorVBO_(0)
    , indexCount_(0)
    , meshLoaded_(false)
    , firstMouse_(true)
    , lastMouseX_(0.0)
    , lastMouseY_(0.0)
    , mouseLeftPressed_(false)
    , mouseRightPressed_(false)
    , wantCaptureKeyboard_(false)
    , wantCaptureMouse_(false) {
}

GLRenderer::~GLRenderer() {
    shutdown();
}

bool GLRenderer::initialize(const RenderParams& params) {
    params_ = params;
    
    // Initialiser GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    // Configuration GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    
    // Créer la fenêtre
    window_ = glfwCreateWindow(params_.windowWidth, params_.windowHeight,
                               params_.windowTitle.c_str(), nullptr, nullptr);
    if (!window_) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(window_);
    glfwSetWindowUserPointer(window_, this);
    
    // Initialiser GLEW (sauf sur macOS)
#ifndef __APPLE__
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return false;
    }
#endif
    
    // Configuration OpenGL
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    
    // Compiler les shaders
    compileShaders();
    
    // Configurer les callbacks
    setupCallbacks();
    
    // Initialiser ImGui si demandé
    if (params_.enableUI) {
        setupImGui();
        editor_ = std::make_unique<GenomeEditor>();
        editor_->initialize();
        
        // Callback pour régénérer le mesh
        editor_->setOnGenerate([this](const Mesh& mesh) {
            this->loadMesh(mesh);
        });
    }
    
    std::cout << "OpenGL Renderer initialized" << std::endl;
    std::cout << "  Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "  Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "  Version: " << glGetString(GL_VERSION) << std::endl;
    
    return true;
}

void GLRenderer::shutdown() {
    if (params_.enableUI) {
        shutdownImGui();
    }
    
    if (VAO_) glDeleteVertexArrays(1, &VAO_);
    if (VBO_) glDeleteBuffers(1, &VBO_);
    if (EBO_) glDeleteBuffers(1, &EBO_);
    if (normalVBO_) glDeleteBuffers(1, &normalVBO_);
    if (colorVBO_) glDeleteBuffers(1, &colorVBO_);
    if (shaderProgram_) glDeleteProgram(shaderProgram_);
    
    if (window_) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
    }
    
    glfwTerminate();
}

void GLRenderer::compileShaders() {
    // Compiler vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glCompileShader(vertexShader);
    
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        std::cerr << "Vertex shader compilation failed:\n" << infoLog << std::endl;
    }
    
    // Compiler fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(fragmentShader);
    
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
        std::cerr << "Fragment shader compilation failed:\n" << infoLog << std::endl;
    }
    
    // Linker le programme
    shaderProgram_ = glCreateProgram();
    glAttachShader(shaderProgram_, vertexShader);
    glAttachShader(shaderProgram_, fragmentShader);
    glLinkProgram(shaderProgram_);
    
    glGetProgramiv(shaderProgram_, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram_, 512, nullptr, infoLog);
        std::cerr << "Shader program linking failed:\n" << infoLog << std::endl;
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

bool GLRenderer::loadMesh(const Mesh& mesh) {
    if (!mesh.isValid()) {
        std::cerr << "Invalid mesh" << std::endl;
        return false;
    }
    
    clearMesh();
    setupMeshBuffers(mesh);
    meshLoaded_ = true;
    
    std::cout << "Mesh loaded: " << mesh.vertices.size() / 3 << " vertices, "
              << mesh.indices.size() / 3 << " triangles" << std::endl;
    
    return true;
}

void GLRenderer::setupMeshBuffers(const Mesh& mesh) {
    indexCount_ = mesh.indices.size();
    
    // Créer VAO
    glGenVertexArrays(1, &VAO_);
    glBindVertexArray(VAO_);
    
    // VBO pour vertices
    glGenBuffers(1, &VBO_);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float),
                 mesh.vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // VBO pour normals
    glGenBuffers(1, &normalVBO_);
    glBindBuffer(GL_ARRAY_BUFFER, normalVBO_);
    glBufferData(GL_ARRAY_BUFFER, mesh.normals.size() * sizeof(float),
                 mesh.normals.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    
    // VBO pour colors
    glGenBuffers(1, &colorVBO_);
    glBindBuffer(GL_ARRAY_BUFFER, colorVBO_);
    glBufferData(GL_ARRAY_BUFFER, mesh.colors.size() * sizeof(float),
                 mesh.colors.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(2);
    
    // EBO pour indices
    glGenBuffers(1, &EBO_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(unsigned int),
                 mesh.indices.data(), GL_STATIC_DRAW);
    
    glBindVertexArray(0);
}

void GLRenderer::clearMesh() {
    if (VAO_) glDeleteVertexArrays(1, &VAO_);
    if (VBO_) glDeleteBuffers(1, &VBO_);
    if (EBO_) glDeleteBuffers(1, &EBO_);
    if (normalVBO_) glDeleteBuffers(1, &normalVBO_);
    if (colorVBO_) glDeleteBuffers(1, &colorVBO_);
    
    VAO_ = VBO_ = EBO_ = normalVBO_ = colorVBO_ = 0;
    meshLoaded_ = false;
}

void GLRenderer::setupCallbacks() {
    glfwSetFramebufferSizeCallback(window_, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window_, mouseButtonCallback);
    glfwSetCursorPosCallback(window_, cursorPosCallback);
    glfwSetScrollCallback(window_, scrollCallback);
    glfwSetKeyCallback(window_, keyCallback);
}

void GLRenderer::setupImGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Style
    ImGui::StyleColorsDark();
    
    // Backends
    const char* glsl_version = "#version 330";
    ImGui_ImplGlfw_InitForOpenGL(window_, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
}

void GLRenderer::shutdownImGui() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void GLRenderer::renderLoop() {
    while (!glfwWindowShouldClose(window_)) {
        // Poll events avant ImGui
        glfwPollEvents();
        
        // Update ImGui capture state
        if (params_.enableUI) {
            ImGuiIO& io = ImGui::GetIO();
            wantCaptureKeyboard_ = io.WantCaptureKeyboard;
            wantCaptureMouse_ = io.WantCaptureMouse;
        }
        
        processInput();
        render();
        glfwSwapBuffers(window_);
    }
}

bool GLRenderer::shouldClose() const {
    return window_ && glfwWindowShouldClose(window_);
}

void GLRenderer::processInput() {
    if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window_, true);
    }
    
    if (glfwGetKey(window_, GLFW_KEY_R) == GLFW_PRESS) {
        camera_->reset();
    }
    
    if (glfwGetKey(window_, GLFW_KEY_W) == GLFW_PRESS) {
        params_.enableWireframe = !params_.enableWireframe;
        glPolygonMode(GL_FRONT_AND_BACK, params_.enableWireframe ? GL_LINE : GL_FILL);
    }
}

void GLRenderer::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Render 3D scene
    if (meshLoaded_ && shaderProgram_) {
        glUseProgram(shaderProgram_);
    
    // Matrices
    float model[16];
    for (int i = 0; i < 16; ++i) model[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    
    float view[16];
    camera_->getViewMatrix(view);
    
    int width, height;
    glfwGetFramebufferSize(window_, &width, &height);
    float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
    
    float projection[16];
    camera_->getProjectionMatrix(projection, aspectRatio);
    
    // Envoyer les uniforms
    int modelLoc = glGetUniformLocation(shaderProgram_, "model");
    int viewLoc = glGetUniformLocation(shaderProgram_, "view");
    int projLoc = glGetUniformLocation(shaderProgram_, "projection");
    
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, model);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, view);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, projection);
    
    // Position caméra et lumière
    auto camPos = camera_->getPosition();
    glUniform3f(glGetUniformLocation(shaderProgram_, "viewPos"),
                camPos[0], camPos[1], camPos[2]);
    glUniform3f(glGetUniformLocation(shaderProgram_, "lightPos"), 10.0f, 10.0f, 10.0f);
    glUniform1i(glGetUniformLocation(shaderProgram_, "enableLighting"), params_.enableLighting);
    
        // Dessiner le mesh
        glBindVertexArray(VAO_);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount_), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
    
    // Render UI
    if (params_.enableUI) {
        renderUI();
    }
}

void GLRenderer::renderUI() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    
    if (editor_) {
        editor_->render();
    }
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// Callbacks statiques
void GLRenderer::framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void GLRenderer::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    GLRenderer* renderer = static_cast<GLRenderer*>(glfwGetWindowUserPointer(window));
    
    // Si ImGui capture la souris, ne pas gérer pour la caméra
    if (renderer->wantCaptureMouse_) return;
    
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        renderer->mouseLeftPressed_ = (action == GLFW_PRESS);
        renderer->firstMouse_ = true;
    }
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        renderer->mouseRightPressed_ = (action == GLFW_PRESS);
        renderer->firstMouse_ = true;
    }
}

void GLRenderer::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    GLRenderer* renderer = static_cast<GLRenderer*>(glfwGetWindowUserPointer(window));
    
    // Si ImGui capture la souris, ne pas gérer pour la caméra
    if (renderer->wantCaptureMouse_) return;
    
    if (renderer->firstMouse_) {
        renderer->lastMouseX_ = xpos;
        renderer->lastMouseY_ = ypos;
        renderer->firstMouse_ = false;
        return;
    }
    
    double deltaX = xpos - renderer->lastMouseX_;
    double deltaY = renderer->lastMouseY_ - ypos;
    
    renderer->lastMouseX_ = xpos;
    renderer->lastMouseY_ = ypos;
    
    if (renderer->mouseLeftPressed_) {
        // Rotation
        float sensitivity = 0.005f;
        renderer->camera_->rotate(static_cast<float>(deltaX) * sensitivity,
                                 static_cast<float>(deltaY) * sensitivity);
    }
    
    if (renderer->mouseRightPressed_) {
        // Pan
        renderer->camera_->pan(static_cast<float>(-deltaX), static_cast<float>(-deltaY));
    }
}

void GLRenderer::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    GLRenderer* renderer = static_cast<GLRenderer*>(glfwGetWindowUserPointer(window));
    
    // Si ImGui capture la souris, ne pas gérer pour la caméra
    if (renderer->wantCaptureMouse_) return;
    
    renderer->camera_->zoom(static_cast<float>(yoffset));
}

void GLRenderer::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action != GLFW_PRESS) return;
    
    GLRenderer* renderer = static_cast<GLRenderer*>(glfwGetWindowUserPointer(window));
    
    // Si ImGui capture le clavier, ne pas traiter les touches
    if (renderer->wantCaptureKeyboard_) return;
    
    if (key == GLFW_KEY_L) {
        renderer->params_.enableLighting = !renderer->params_.enableLighting;
        std::cout << "Lighting: " << (renderer->params_.enableLighting ? "ON" : "OFF") << std::endl;
    }
}

} // namespace phenolab
