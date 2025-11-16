#include "Viewport3D.h"
#include "renderer/OrbitCamera.h"
#include "renderer/InputManager.h"
#include "renderer/Shader.h"
#include "renderer/GLMesh.h"
#include "renderer/RayCaster.h"
#include "renderer/MeshBuilder.h"
#include "core/evo/Embryo.h"
#include "biology/Cell.h"
#include <imgui.h>
#include <iostream>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Silencer les avertissements OpenGL sur macOS
#define GL_SILENCE_DEPRECATION

namespace PhenoLab {

Viewport3D::Viewport3D()
    : m_width(800)
    , m_height(600)
    , m_framebuffer(0)
    , m_colorTexture(0)
    , m_depthRenderbuffer(0)
    , m_clearColor(0.2f, 0.25f, 0.3f, 1.0f)
    , m_showGrid(true)
    , m_showTestCube(true)
    , m_showCameraDebug(true)
    , m_camera(std::make_unique<phenolab::OrbitCamera>())
    , m_inputManager(std::make_unique<phenolab::InputManager>())
    , m_isHovered(false)
    , m_lastMousePos(0.0f, 0.0f)
    , m_modelMatrix(1.0f)
    , m_viewMatrix(1.0f)
    , m_projectionMatrix(1.0f)
    , m_hoveredObject(false)
    , m_selectedObject(false)
    , m_currentMousePos(0.0f, 0.0f)
    , m_viewportMode(ViewportMode::Organism)
    , m_showWireframe(false)
    , m_showNormals(false)
    , m_showBoundingBox(false)
    , m_showAxes(false)
    , m_showEmbryoGrid(false)
    , m_embryo(nullptr)
    , m_lightIntensity(1.0f)
    , m_ambientLight(0.3f)
    , m_selectedMorphogen("")
    , m_morphogenOpacity(0.5f)
{
    createFramebuffer(m_width, m_height);
    setupInputCallbacks();
    initializeRenderResources();
    std::cout << "Viewport3D créé (" << m_width << "x" << m_height << ") - Mode Evo-Devo activé" << std::endl;
}

Viewport3D::~Viewport3D() {
    destroyFramebuffer();
}

void Viewport3D::render() {
    // Obtenir la taille disponible pour le viewport
    ImVec2 viewportSize = ImGui::GetContentRegionAvail();
    int newWidth = static_cast<int>(viewportSize.x);
    int newHeight = static_cast<int>(viewportSize.y);

    // Redimensionner le framebuffer si nécessaire
    if (newWidth != m_width || newHeight != m_height) {
        if (newWidth > 0 && newHeight > 0) {
            m_width = newWidth;
            m_height = newHeight;
            createFramebuffer(m_width, m_height);
        }
    }

    // Rendu dans le framebuffer
    if (m_framebuffer != 0 && m_width > 0 && m_height > 0) {
        // Bind le framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
        glViewport(0, 0, m_width, m_height);

        // Clear
        glClearColor(m_clearColor.r, m_clearColor.g, m_clearColor.b, m_clearColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Activer le test de profondeur
        glEnable(GL_DEPTH_TEST);

        // Process pending mesh upload (deferred from callback to render context)
        if (m_pendingMeshUpload) {
            std::cout << "Viewport3D: Uploading mesh in render context..." << std::endl;
            
            // Create GLMesh without uploading (default constructor)
            m_generatedMesh = std::make_unique<phenolab::GLMesh>();
            
            // Upload in the correct OpenGL context
            m_generatedMesh->upload(m_pendingMeshUpload->vertices, m_pendingMeshUpload->indices);
            
            // Store bbox for later framing
            m_currentMeshBBox = m_pendingMeshUpload->bbox;
            
            // Auto-frame if requested
            if (m_pendingMeshUpload->autoFrame && m_camera) {
                const auto& bbox = m_pendingMeshUpload->bbox;
                glm::vec3 center(
                    (bbox.minX + bbox.maxX) * 0.5f,
                    (bbox.minY + bbox.maxY) * 0.5f,
                    (bbox.minZ + bbox.maxZ) * 0.5f
                );
                glm::vec3 extents(
                    bbox.maxX - bbox.minX,
                    bbox.maxY - bbox.minY,
                    bbox.maxZ - bbox.minZ
                );
                float radius = glm::length(extents) * 0.5f;
                m_camera->frameObject(center, radius);
            }
            
            // Clear pending upload
            m_pendingMeshUpload.reset();
            std::cout << "Viewport3D: Mesh uploaded successfully!" << std::endl;
        }

        // Update shader matrices
        updateShaderMatrices();

        // Dessiner la grille si activée (still using immediate mode for simplicity)
        // TODO: Convert drawGrid() to use shaders for OpenGL Core Profile compatibility
        // Temporarily disabled because glBegin/glEnd not available in Core Profile
        // if (m_showGrid) {
        //     drawGrid();
        // }

        // ===== RENDU BASÉ SUR LE MODE DE VISUALISATION =====
        if (m_shader && m_shader->isValid()) {
            // Mode Organism: afficher le mesh final
            if (m_viewportMode == ViewportMode::Organism) {
                if (m_generatedMesh) {
                    drawTestCube();  // Utilise la même logique mais avec m_generatedMesh
                } else if (m_showTestCube && m_testCubeMesh) {
                    drawTestCube();  // Fallback: cube de test
                }
            }
            // Mode Cells: afficher les cellules de l'embryon
            else if (m_viewportMode == ViewportMode::Cells) {
                drawCells();
            }
            // Mode Morphogens: heatmap des morphogènes
            else if (m_viewportMode == ViewportMode::Morphogens) {
                drawCells();  // Draw cells first
                drawMorphogenHeatmap();  // Overlay morphogen colors
            }
            // Mode Axes: afficher les axes de développement
            else if (m_viewportMode == ViewportMode::Axes) {
                drawDevelopmentAxes();
                if (m_embryo) {
                    drawCells();  // Show cells faintly with axes
                }
            }
            // Mode Wireframe: afficher le wireframe du mesh
            else if (m_viewportMode == ViewportMode::Wireframe) {
                drawWireframe();
            }

            // Options de rendu supplémentaires (indépendantes du mode)
            if (m_showWireframe && m_viewportMode != ViewportMode::Wireframe) {
                drawWireframe();
            }
            if (m_showNormals) {
                drawNormals();
            }
            if (m_showBoundingBox) {
                drawBoundingBox();
            }
            if (m_showAxes) {
                drawDevelopmentAxes();
            }
            if (m_showEmbryoGrid) {
                drawEmbryoGrid();
            }
        } else {
            static bool loggedShaderError = false;
            if (!loggedShaderError) {
                std::cout << "Cannot draw mesh: shader=" << (m_shader ? "exists" : "nullptr") 
                          << ", valid=" << (m_shader ? (m_shader->isValid() ? "yes" : "NO") : "N/A") << std::endl;
                loggedShaderError = true;
            }
        }

        // Désactiver le test de profondeur
        glDisable(GL_DEPTH_TEST);

        // Unbind le framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // Afficher la texture dans ImGui
        ImGui::BeginChild("Viewport3DContent", viewportSize, false, 
                         ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        
        // Afficher la texture (inversée verticalement car OpenGL a l'origine en bas)
        ImGui::Image((void*)(intptr_t)m_colorTexture, 
                     ImVec2((float)m_width, (float)m_height),
                     ImVec2(0, 1), ImVec2(1, 0));
        
        // Gérer l'input après l'affichage pour détecter le hover
        handleInput(nullptr);
        
        // Update hover state based on mouse position
        updateHoverState();
        
        ImGui::EndChild();
    }

    // Afficher le panneau de debug de la caméra
    renderCameraDebugPanel();
}

void Viewport3D::setClearColor(float r, float g, float b, float a) {
    m_clearColor = glm::vec4(r, g, b, a);
}

void Viewport3D::createFramebuffer(int width, int height) {
    // Détruire l'ancien framebuffer si existant
    if (m_framebuffer != 0) {
        destroyFramebuffer();
    }

    // Créer le framebuffer
    glGenFramebuffers(1, &m_framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);

    // Créer la texture de couleur
    glGenTextures(1, &m_colorTexture);
    glBindTexture(GL_TEXTURE_2D, m_colorTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_colorTexture, 0);

    // Créer le renderbuffer de profondeur
    glGenRenderbuffers(1, &m_depthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, m_depthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depthRenderbuffer);

    // Vérifier que le framebuffer est complet
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "Erreur: Framebuffer incomplet!" << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    
    std::cout << "Framebuffer créé: " << width << "x" << height << std::endl;
}

void Viewport3D::destroyFramebuffer() {
    if (m_colorTexture != 0) {
        glDeleteTextures(1, &m_colorTexture);
        m_colorTexture = 0;
    }
    if (m_depthRenderbuffer != 0) {
        glDeleteRenderbuffers(1, &m_depthRenderbuffer);
        m_depthRenderbuffer = 0;
    }
    if (m_framebuffer != 0) {
        glDeleteFramebuffers(1, &m_framebuffer);
        m_framebuffer = 0;
    }
}

void Viewport3D::drawGrid() {
    // Dessiner une grille simple au sol avec OpenGL immediate mode (pour l'instant)
    // IMPORTANT: Utiliser les matrices de la caméra OrbitCamera
    
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(m_projectionMatrix));

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(m_viewMatrix));

    // Dessiner la grille
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_LINES);
    
    float gridSize = 10.0f;
    int gridLines = 20;
    float step = gridSize / gridLines;
    
    for (int i = 0; i <= gridLines; ++i) {
        float pos = -gridSize / 2.0f + i * step;
        // Lignes parallèles à X
        glVertex3f(-gridSize / 2.0f, 0.0f, pos);
        glVertex3f(gridSize / 2.0f, 0.0f, pos);
        // Lignes parallèles à Z
        glVertex3f(pos, 0.0f, -gridSize / 2.0f);
        glVertex3f(pos, 0.0f, gridSize / 2.0f);
    }
    
    glEnd();

    // Axes de référence
    glBegin(GL_LINES);
    // Axe X (rouge)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(2.0f, 0.0f, 0.0f);
    // Axe Y (vert)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 2.0f, 0.0f);
    // Axe Z (bleu)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 2.0f);
    glEnd();
}

void Viewport3D::drawTestCube() {
    // Draw generated mesh or test cube using modern OpenGL with shaders
    if (!m_shader) {
        return;
    }

    // Determine which mesh to draw
    phenolab::GLMesh* meshToDraw = nullptr;
    if (m_generatedMesh) {
        meshToDraw = m_generatedMesh.get();
        static bool loggedOnce = false;
        if (!loggedOnce) {
            std::cout << "Drawing generated mesh (vertices: " << m_generatedMesh->getVertexCount() 
                      << ", indices: " << m_generatedMesh->getIndexCount() << ")" << std::endl;
            loggedOnce = true;
        }
    } else if (m_testCubeMesh) {
        meshToDraw = m_testCubeMesh.get();
    }

    if (!meshToDraw) {
        return;
    }

    m_shader->use();
    
    // Upload matrices (must be done after use() and before draw())
    m_shader->setMat4("uModel", m_modelMatrix);
    m_shader->setMat4("uView", m_viewMatrix);
    m_shader->setMat4("uProjection", m_projectionMatrix);
    
    // Calculate and upload normal matrix
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(m_modelMatrix)));
    m_shader->setMat3("uNormalMatrix", normalMatrix);
    
    // Upload lighting parameters
    m_shader->setVec3("uLightDir", glm::vec3(-0.5f, -1.0f, -0.5f));
    m_shader->setVec3("uLightColor", glm::vec3(1.0f, 1.0f, 1.0f));
    m_shader->setVec3("uViewPos", m_camera->getPosition());
    m_shader->setFloat("uAmbientStrength", 0.3f);
    m_shader->setFloat("uSpecularStrength", 0.5f);
    
    // Apply highlight tint based on hover/selection state
    if (m_selectedObject) {
        // Selection: strong yellow tint
        m_shader->setVec3("uHighlightColor", glm::vec3(1.0f, 0.9f, 0.0f));
        m_shader->setFloat("uHighlightStrength", 0.4f);
    } else if (m_hoveredObject) {
        // Hover: subtle white tint
        m_shader->setVec3("uHighlightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        m_shader->setFloat("uHighlightStrength", 0.2f);
    } else {
        // No highlight
        m_shader->setFloat("uHighlightStrength", 0.0f);
    }
    
    // Bind VAO before drawing
    meshToDraw->bind();
    meshToDraw->draw();
    m_shader->unuse();
}

void Viewport3D::setGeneratedMesh(phenolab::GLMesh&& mesh, const phenolab::BoundingBox& bbox, bool autoFrame) {
    // Store the generated mesh
    m_generatedMesh = std::make_unique<phenolab::GLMesh>(std::move(mesh));
    
    // Auto-frame camera on the new mesh if requested
    if (autoFrame && m_generatedMesh) {
        // Calculate center and radius from bounding box
        glm::vec3 center(
            (bbox.minX + bbox.maxX) * 0.5f,
            (bbox.minY + bbox.maxY) * 0.5f,
            (bbox.minZ + bbox.maxZ) * 0.5f
        );
        
        glm::vec3 extents(
            bbox.maxX - bbox.minX,
            bbox.maxY - bbox.minY,
            bbox.maxZ - bbox.minZ
        );
        float radius = glm::length(extents) * 0.5f;
        
        // Frame the object with camera
        if (m_camera) {
            m_camera->frameObject(center, radius);
        }
    }
}

void Viewport3D::setGeneratedMeshData(const std::vector<phenolab::Vertex>& vertices,
                                       const std::vector<uint32_t>& indices,
                                       const phenolab::BoundingBox& bbox,
                                       bool autoFrame) {
    // Store data for deferred upload during render (in proper OpenGL context)
    m_pendingMeshUpload = std::make_unique<PendingMeshUpload>();
    m_pendingMeshUpload->vertices = vertices;
    m_pendingMeshUpload->indices = indices;
    m_pendingMeshUpload->bbox = bbox;
    m_pendingMeshUpload->autoFrame = autoFrame;
    
    std::cout << "Viewport3D: Mesh data stored, will upload in render context (" 
              << vertices.size() << " vertices, " << indices.size() << " indices)" << std::endl;
}

void Viewport3D::clearGeneratedMesh() {
    m_generatedMesh.reset();
    m_pendingMeshUpload.reset();
}

void Viewport3D::setupInputCallbacks() {
    // Configure les callbacks pour connecter InputManager à OrbitCamera
    
    // Rotation: mise à jour de l'azimuth et elevation
    m_inputManager->setRotateCallback([this](double deltaAzimuth, double deltaElevation) {
        m_camera->rotate(deltaAzimuth, deltaElevation);
    });

    // Zoom: mise à jour de la distance
    m_inputManager->setZoomCallback([this](double delta) {
        m_camera->zoom(delta);
    });

    // Pan: déplacement de la cible
    m_inputManager->setPanCallback([this](double deltaX, double deltaY) {
        m_camera->pan(deltaX, deltaY);
    });
}

void Viewport3D::handleInput(GLFWwindow* window) {
    // Détecter si le viewport est survolé
    m_isHovered = ImGui::IsItemHovered();
    m_inputManager->setViewportFocused(m_isHovered);

    // Traiter les événements souris si le viewport est survolé
    if (m_isHovered) {
        // Position de la souris
        ImVec2 mousePos = ImGui::GetMousePos();
        ImVec2 windowPos = ImGui::GetWindowPos();
        ImVec2 cursorPos = ImGui::GetCursorPos();
        
        // Position relative au viewport
        double x = mousePos.x - windowPos.x - cursorPos.x;
        double y = mousePos.y - windowPos.y - cursorPos.y;

        // Update current mouse position for hover detection
        m_currentMousePos = glm::vec2(x, y);

        // Boutons souris
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            bool shift = ImGui::GetIO().KeyShift;
            
            // Handle selection on left click (if not in camera control mode)
            if (!shift) {
                phenolab::RayHit hit = performPicking(x, y);
                if (hit.isValid()) {
                    m_selectedObject = true;
                } else {
                    m_selectedObject = false; // Deselect on background click
                }
            }
            
            m_inputManager->onMouseButtonDown(phenolab::InputManager::MouseButton::Left, x, y, shift);
        }
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Middle)) {
            m_inputManager->onMouseButtonDown(phenolab::InputManager::MouseButton::Middle, x, y, false);
        }
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            m_inputManager->onMouseButtonDown(phenolab::InputManager::MouseButton::Right, x, y, false);
        }

        // Release
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            m_inputManager->onMouseButtonUp(phenolab::InputManager::MouseButton::Left);
        }
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Middle)) {
            m_inputManager->onMouseButtonUp(phenolab::InputManager::MouseButton::Middle);
        }
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Right)) {
            m_inputManager->onMouseButtonUp(phenolab::InputManager::MouseButton::Right);
        }

        // Mouvement
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0.0f) || 
            ImGui::IsMouseDragging(ImGuiMouseButton_Middle, 0.0f)) {
            m_inputManager->onMouseMove(x, y);
        }

        // Scroll
        float wheelY = ImGui::GetIO().MouseWheel;
        if (wheelY != 0.0f) {
            m_inputManager->onMouseScroll(wheelY);
        }

        m_lastMousePos = glm::vec2(x, y);
    }
}

void Viewport3D::renderCameraDebugPanel() {
    if (!m_showCameraDebug) {
        return;
    }

    ImGui::Begin("Camera Debug", &m_showCameraDebug);

    // Sliders pour les paramètres de la caméra
    float azimuth = static_cast<float>(m_camera->getAzimuth());
    float elevation = static_cast<float>(m_camera->getElevation());
    float distance = static_cast<float>(m_camera->getDistance());

    if (ImGui::SliderFloat("Azimuth", &azimuth, 0.0f, 360.0f, "%.1f°")) {
        m_camera->setAzimuth(azimuth);
    }

    if (ImGui::SliderFloat("Elevation", &elevation, -89.0f, 89.0f, "%.1f°")) {
        m_camera->setElevation(elevation);
    }

    if (ImGui::SliderFloat("Distance", &distance, 0.1f, 50.0f, "%.2f", ImGuiSliderFlags_Logarithmic)) {
        m_camera->setDistance(distance);
    }

    ImGui::Separator();

    // Affichage de la position et target
    glm::vec3 pos = m_camera->getPosition();
    glm::vec3 target = m_camera->getTarget();

    ImGui::Text("Position: (%.2f, %.2f, %.2f)", pos.x, pos.y, pos.z);
    ImGui::Text("Target:   (%.2f, %.2f, %.2f)", target.x, target.y, target.z);

    ImGui::Separator();

    // Bouton Reset
    if (ImGui::Button("Reset Camera")) {
        m_camera->reset();
    }

    ImGui::SameLine();

    // Bouton Frame Scene
    if (ImGui::Button("Frame Scene")) {
        // Cadrer sur une sphère de rayon 5 au centre
        m_camera->frameObject(glm::vec3(0.0f, 0.0f, 0.0f), 5.0f);
    }

    ImGui::Separator();

    // Informations sur l'input
    ImGui::Text("Viewport Hovered: %s", m_isHovered ? "Yes" : "No");
    
    const char* modeStr = "None";
    auto mode = m_inputManager->getControlMode();
    if (mode == phenolab::InputManager::ControlMode::Rotate) modeStr = "Rotate";
    else if (mode == phenolab::InputManager::ControlMode::Pan) modeStr = "Pan";
    else if (mode == phenolab::InputManager::ControlMode::Zoom) modeStr = "Zoom";
    
    ImGui::Text("Control Mode: %s", modeStr);

    ImGui::Separator();

    // Sensibilités
    float rotateSens = static_cast<float>(m_inputManager->getRotateSensitivity());
    float zoomSens = static_cast<float>(m_inputManager->getZoomSensitivity());
    float panSens = static_cast<float>(m_inputManager->getPanSensitivity());

    if (ImGui::SliderFloat("Rotate Sensitivity", &rotateSens, 0.1f, 2.0f, "%.2f")) {
        m_inputManager->setRotateSensitivity(rotateSens);
    }

    if (ImGui::SliderFloat("Zoom Sensitivity", &zoomSens, 0.01f, 0.5f, "%.3f")) {
        m_inputManager->setZoomSensitivity(zoomSens);
    }

    if (ImGui::SliderFloat("Pan Sensitivity", &panSens, 0.0001f, 0.01f, "%.4f", ImGuiSliderFlags_Logarithmic)) {
        m_inputManager->setPanSensitivity(panSens);
    }

    ImGui::End();
}

void Viewport3D::initializeRenderResources() {
    // Create shader
    m_shader = std::make_unique<phenolab::Shader>();
    try {
        // Try multiple paths (working directory might be build/ or project root)
        std::vector<std::string> possiblePaths = {
            "assets/shaders/basic.vert",
            "../assets/shaders/basic.vert"
        };
        
        bool loaded = false;
        for (const auto& vertPath : possiblePaths) {
            std::string fragPath = vertPath;
            fragPath.replace(fragPath.find(".vert"), 5, ".frag");
            try {
                m_shader->loadFromFile(vertPath, fragPath);
                if (m_shader->isValid()) {
                    std::cout << "Shaders loaded successfully from " << vertPath << " (programID=" << m_shader->getProgramID() << ")" << std::endl;
                    loaded = true;
                    break;
                }
            } catch (const std::exception&) {
                // Try next path
                continue;
            }
        }
        
        if (!loaded) {
            std::cerr << "Failed to load shaders from any path" << std::endl;
            std::cerr << "Error log: " << m_shader->getErrorLog() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Failed to load shaders: " << e.what() << std::endl;
        std::cerr << "Error log: " << m_shader->getErrorLog() << std::endl;
    }

    // Create test cube mesh
    std::vector<phenolab::Vertex> vertices;
    std::vector<uint32_t> indices;

    // Cube vertices (8 corners)
    float size = 0.5f;
    glm::vec3 cubeVertices[8] = {
        {-size, -size, -size}, {size, -size, -size}, {size, size, -size}, {-size, size, -size},
        {-size, -size, size}, {size, -size, size}, {size, size, size}, {-size, size, size}
    };

    // Cube faces (6 faces, each with 4 vertices)
    struct Face {
        int v[4];
        glm::vec3 normal;
        glm::vec3 color;
    };

    Face faces[6] = {
        {{4, 5, 6, 7}, {0, 0, 1}, {1.0f, 0.3f, 0.3f}},   // Front (red)
        {{1, 0, 3, 2}, {0, 0, -1}, {0.3f, 1.0f, 0.3f}},  // Back (green)
        {{3, 7, 6, 2}, {0, 1, 0}, {0.3f, 0.3f, 1.0f}},   // Top (blue)
        {{0, 4, 5, 1}, {0, -1, 0}, {1.0f, 1.0f, 0.3f}},  // Bottom (yellow)
        {{5, 1, 2, 6}, {1, 0, 0}, {0.3f, 1.0f, 1.0f}},   // Right (cyan)
        {{0, 4, 7, 3}, {-1, 0, 0}, {1.0f, 0.3f, 1.0f}}   // Left (magenta)
    };

    // Build mesh data
    for (int f = 0; f < 6; f++) {
        uint32_t baseIdx = vertices.size();
        
        // Add 4 vertices for this face
        for (int v = 0; v < 4; v++) {
            phenolab::Vertex vertex;
            glm::vec3 pos = cubeVertices[faces[f].v[v]];
            glm::vec3 normal = faces[f].normal;
            glm::vec3 color = faces[f].color;
            
            vertex.position[0] = pos.x;
            vertex.position[1] = pos.y;
            vertex.position[2] = pos.z;
            
            vertex.normal[0] = normal.x;
            vertex.normal[1] = normal.y;
            vertex.normal[2] = normal.z;
            
            vertex.color[0] = color.r;
            vertex.color[1] = color.g;
            vertex.color[2] = color.b;
            
            vertex.material[0] = 0.5f;  // roughness
            vertex.material[1] = 0.0f;  // metallic
            
            vertices.push_back(vertex);
        }
        
        // Add 2 triangles (6 indices) for this face
        indices.push_back(baseIdx + 0);
        indices.push_back(baseIdx + 1);
        indices.push_back(baseIdx + 2);
        indices.push_back(baseIdx + 0);
        indices.push_back(baseIdx + 2);
        indices.push_back(baseIdx + 3);
    }

    // Create and upload mesh
    m_testCubeMesh = std::make_unique<phenolab::GLMesh>();
    m_testCubeMesh->upload(vertices, indices);

    std::cout << "Test cube mesh created: " << vertices.size() << " vertices, " 
              << indices.size() / 3 << " triangles" << std::endl;
}

void Viewport3D::updateShaderMatrices() {
    // Calculate aspect ratio
    float aspectRatio = m_width > 0 && m_height > 0 ? 
                        static_cast<float>(m_width) / static_cast<float>(m_height) : 1.0f;

    // Get matrices from camera
    m_viewMatrix = m_camera->getViewMatrix();
    m_projectionMatrix = m_camera->getProjectionMatrix(aspectRatio);

    // Model matrix - identity for generated meshes (they already have correct positions)
    // Rotation animation only for test cube
    if (!m_generatedMesh && m_showTestCube) {
        static float rotation = 0.0f;
        rotation += 0.5f;
        m_modelMatrix = glm::mat4(1.0f);
        m_modelMatrix = glm::translate(m_modelMatrix, glm::vec3(0.0f, 1.0f, 0.0f));
        m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(rotation), glm::vec3(0.0f, 1.0f, 0.0f));
    } else {
        // For generated meshes, use identity matrix (mesh is already at correct position)
        m_modelMatrix = glm::mat4(1.0f);
    }
}

phenolab::RayHit Viewport3D::performPicking(float mouseX, float mouseY) {
    // Create ray from mouse position
    phenolab::Ray ray = phenolab::RayCaster::createRayFromScreen(
        mouseX, mouseY,
        m_width, m_height,
        m_viewMatrix, m_projectionMatrix
    );

    // For now, test against the test cube mesh
    // Extract vertices and indices from test cube
    if (!m_testCubeMesh) {
        return phenolab::RayHit(); // Invalid hit
    }

    // We need to transform the cube vertices by the model matrix
    // For now, create a simple test with cube at origin
    std::vector<glm::vec3> vertices = {
        // Front face
        glm::vec3(-0.5f, -0.5f,  0.5f),
        glm::vec3( 0.5f, -0.5f,  0.5f),
        glm::vec3( 0.5f,  0.5f,  0.5f),
        glm::vec3(-0.5f,  0.5f,  0.5f),
        // Back face
        glm::vec3(-0.5f, -0.5f, -0.5f),
        glm::vec3(-0.5f,  0.5f, -0.5f),
        glm::vec3( 0.5f,  0.5f, -0.5f),
        glm::vec3( 0.5f, -0.5f, -0.5f)
    };

    std::vector<uint32_t> indices = {
        // Front
        0, 1, 2, 2, 3, 0,
        // Back
        4, 5, 6, 6, 7, 4,
        // Left
        4, 0, 3, 3, 5, 4,
        // Right
        1, 7, 6, 6, 2, 1,
        // Top
        3, 2, 6, 6, 5, 3,
        // Bottom
        4, 7, 1, 1, 0, 4
    };

    // Transform vertices by model matrix
    std::vector<glm::vec3> transformedVertices;
    transformedVertices.reserve(vertices.size());
    for (const auto& v : vertices) {
        glm::vec4 transformed = m_modelMatrix * glm::vec4(v, 1.0f);
        transformedVertices.push_back(glm::vec3(transformed));
    }

    // Simple normals (not used for picking, but required by intersectMesh)
    std::vector<glm::vec3> normals(vertices.size(), glm::vec3(0.0f, 1.0f, 0.0f));

    // Perform intersection test
    return phenolab::RayCaster::intersectMesh(ray, transformedVertices, indices, normals);
}

void Viewport3D::updateHoverState() {
    if (!m_isHovered) {
        m_hoveredObject = false;
        return;
    }

    // Perform picking at current mouse position
    phenolab::RayHit hit = performPicking(m_currentMousePos.x, m_currentMousePos.y);
    m_hoveredObject = hit.isValid();
}

// ============================================================================
// Evo-Devo Visualization Methods
// ============================================================================

void Viewport3D::setViewportMode(ViewportMode mode) {
    m_viewportMode = mode;
}

void Viewport3D::setEmbryo(const phenolab::Embryo* embryo) {
    m_embryo = embryo;
    m_pickedCellInfo = std::nullopt;
}

std::optional<Viewport3D::CellPickInfo> Viewport3D::pickCell(float screenX, float screenY) {
    if (!m_embryo || !m_camera) {
        return std::nullopt;
    }

    // Calculate aspect ratio
    float aspectRatio = (m_height > 0) ? (static_cast<float>(m_width) / static_cast<float>(m_height)) : 1.0f;

    // Create ray from screen coordinates
    phenolab::Ray ray = phenolab::RayCaster::createRayFromScreen(
        screenX, screenY,
        m_width, m_height,
        m_camera->getViewMatrix(),
        m_camera->getProjectionMatrix(aspectRatio)
    );

    // Find closest cell
    float closestDist = std::numeric_limits<float>::max();
    int closestCell = -1;
    const float defaultCellRadius = 0.1f;  // Default visual radius for cells

    const auto& cells = m_embryo->getCells();
    for (size_t i = 0; i < cells.size(); ++i) {
        const auto& cell = cells[i];
        if (!cell) continue;  // Skip null pointers
        
        // Convert Vec3 to glm::vec3
        const phenolab::Vec3& cellPosVec3 = cell->getPosition();
        glm::vec3 cellPos(cellPosVec3.x, cellPosVec3.y, cellPosVec3.z);
        float cellRadius = defaultCellRadius;  // Cell doesn't have radius, use default

        // Simple sphere intersection
        glm::vec3 oc = ray.origin - cellPos;
        float b = glm::dot(oc, ray.direction);
        float c = glm::dot(oc, oc) - cellRadius * cellRadius;
        float discriminant = b * b - c;

        if (discriminant >= 0) {
            float t = -b - std::sqrt(discriminant);
            if (t > 0 && t < closestDist) {
                closestDist = t;
                closestCell = static_cast<int>(i);
            }
        }
    }

    if (closestCell < 0) {
        return std::nullopt;
    }

    // Build CellPickInfo
    const auto& cell = cells[closestCell];
    CellPickInfo info;
    info.cellIndex = closestCell;
    info.cellType = cell->getTypeString();  // Use string representation
    
    // Convert position
    const phenolab::Vec3& pos = cell->getPosition();
    info.position = glm::vec3(pos.x, pos.y, pos.z);
    
    // Get morphogen concentrations from receptors
    const auto& receptors = cell->getMorphogenReceptors();
    for (const auto& [morphoName, concentration] : receptors) {
        info.morphogenConcentrations[morphoName] = concentration;
    }
    
    // Get neighbor indices from neighbor list
    const auto& neighbors = cell->getNeighbors();
    info.neighborIndices.clear();
    for (const auto& weakNeighbor : neighbors) {
        if (auto neighbor = weakNeighbor.lock()) {
            info.neighborIndices.push_back(neighbor->getId());
        }
    }

    m_pickedCellInfo = info;
    return info;
}

void Viewport3D::setShowWireframe(bool show) { m_showWireframe = show; }
void Viewport3D::setShowNormals(bool show) { m_showNormals = show; }
void Viewport3D::setShowBoundingBox(bool show) { m_showBoundingBox = show; }
void Viewport3D::setShowAxes(bool show) { m_showAxes = show; }
void Viewport3D::setShowEmbryoGrid(bool show) { m_showEmbryoGrid = show; }

void Viewport3D::setLightIntensity(float intensity) {
    m_lightIntensity = glm::clamp(intensity, 0.0f, 2.0f);
}

void Viewport3D::setAmbientLight(float ambient) {
    m_ambientLight = glm::clamp(ambient, 0.0f, 1.0f);
}

void Viewport3D::setMorphogenOpacity(float opacity) {
    m_morphogenOpacity = glm::clamp(opacity, 0.0f, 1.0f);
}

void Viewport3D::drawCells() {
    if (!m_embryo) return;

    // TODO: Implement cell rendering as spheres
    // For each cell in embryo:
    //   - Draw sphere at cell position with cell radius
    //   - Color by cell type
    //   - Highlight picked cell if any
}

void Viewport3D::drawDevelopmentAxes() {
    if (!m_embryo) return;

    // TODO: Implement axes rendering
    // Draw three colored lines for AP (red), DV (green), LR (blue)
    // Use embryo bounding box to determine size
}

void Viewport3D::drawEmbryoGrid() {
    if (!m_embryo) return;

    // TODO: Implement spatial grid visualization
    // Show the cells' spatial organization structure
}

void Viewport3D::drawBoundingBox() {
    if (!m_embryo) return;

    // TODO: Implement bounding box rendering
    // Calculate min/max from all cell positions
    // Draw wireframe box
}

void Viewport3D::drawNormals() {
    if (!m_generatedMesh) return;

    // TODO: Implement normal visualization
    // For each vertex, draw line in normal direction
}

void Viewport3D::drawWireframe() {
    if (!m_generatedMesh) return;

    // TODO: Implement wireframe overlay
    // Draw mesh edges in contrasting color
}

void Viewport3D::drawMorphogenHeatmap() {
    if (!m_embryo || m_selectedMorphogen.empty()) return;

    // TODO: Implement morphogen concentration heatmap
    // Color cells based on selected morphogen concentration
    // Use color gradient (blue = low, red = high)
}

void Viewport3D::renderVisualizationControls() {
    // Camera controls
    ImGui::Text("Camera Controls");
    if (ImGui::Button("🎯 Center on Creature", ImVec2(-FLT_MIN, 0))) {
        frameMesh();
    }
    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), 
                      "🖱️ Left-drag: Rotate | Wheel: Zoom | Right-drag: Pan");
    
    ImGui::Separator();
    ImGui::Text("Visualization Mode");
    if (ImGui::RadioButton("Organism", m_viewportMode == ViewportMode::Organism)) {
        setViewportMode(ViewportMode::Organism);
    }
    if (ImGui::RadioButton("Cells", m_viewportMode == ViewportMode::Cells)) {
        setViewportMode(ViewportMode::Cells);
    }
    if (ImGui::RadioButton("Morphogens", m_viewportMode == ViewportMode::Morphogens)) {
        setViewportMode(ViewportMode::Morphogens);
    }
    if (ImGui::RadioButton("Axes", m_viewportMode == ViewportMode::Axes)) {
        setViewportMode(ViewportMode::Axes);
    }
    if (ImGui::RadioButton("Wireframe", m_viewportMode == ViewportMode::Wireframe)) {
        setViewportMode(ViewportMode::Wireframe);
    }

    ImGui::Separator();
    ImGui::Text("Rendering Options");
    ImGui::Checkbox("Show Wireframe", &m_showWireframe);
    ImGui::Checkbox("Show Normals", &m_showNormals);
    ImGui::Checkbox("Show Bounding Box", &m_showBoundingBox);
    ImGui::Checkbox("Show Axes", &m_showAxes);
    ImGui::Checkbox("Show Embryo Grid", &m_showEmbryoGrid);

    ImGui::Separator();
    ImGui::Text("Lighting");
    ImGui::SliderFloat("Light Intensity", &m_lightIntensity, 0.0f, 2.0f);
    ImGui::SliderFloat("Ambient Light", &m_ambientLight, 0.0f, 1.0f);

    if (m_viewportMode == ViewportMode::Morphogens && m_embryo) {
        ImGui::Separator();
        ImGui::Text("Morphogen Visualization");
        
        // Get available morphogens from first cell
        const auto& cells = m_embryo->getCells();
        if (!cells.empty() && cells[0]) {
            const auto& morphogens = cells[0]->getMorphogenReceptors();
            for (const auto& [name, _] : morphogens) {
                if (ImGui::Selectable(name.c_str(), m_selectedMorphogen == name)) {
                    setMorphogenToVisualize(name);
                }
            }
        }
        
        ImGui::SliderFloat("Opacity", &m_morphogenOpacity, 0.0f, 1.0f);
    }
}

void Viewport3D::renderCellInfoPanel() {
    if (!m_pickedCellInfo.has_value()) {
        ImGui::Text("No cell selected");
        ImGui::TextDisabled("Click on a cell to see details");
        return;
    }

    const auto& info = m_pickedCellInfo.value();
    
    ImGui::Text("Cell Index: %d", info.cellIndex);
    ImGui::Text("Cell Type: %s", info.cellType.c_str());
    ImGui::Text("Position: (%.2f, %.2f, %.2f)", 
                info.position.x, info.position.y, info.position.z);

    ImGui::Separator();
    ImGui::Text("Morphogen Concentrations:");
    for (const auto& [name, concentration] : info.morphogenConcentrations) {
        ImGui::Text("  %s: %.4f", name.c_str(), concentration);
    }

    ImGui::Separator();
    ImGui::Text("Neighbors: %zu", info.neighborIndices.size());
    if (ImGui::TreeNode("Neighbor Indices")) {
        for (int neighborIdx : info.neighborIndices) {
            ImGui::Text("  Cell %d", neighborIdx);
        }
        ImGui::TreePop();
    }
}

void Viewport3D::frameMesh() {
    if (!m_camera) return;
    
    std::cout << "[Viewport3D::frameMesh] Called" << std::endl;
    
    // Frame generated mesh if available
    if (m_generatedMesh) {
        const auto& bbox = m_currentMeshBBox;
        glm::vec3 center(
            (bbox.minX + bbox.maxX) * 0.5f,
            (bbox.minY + bbox.maxY) * 0.5f,
            (bbox.minZ + bbox.maxZ) * 0.5f
        );
        glm::vec3 extents(
            bbox.maxX - bbox.minX,
            bbox.maxY - bbox.minY,
            bbox.maxZ - bbox.minZ
        );
        float radius = glm::length(extents) * 0.5f;
        
        std::cout << "  Framing generated mesh:" << std::endl;
        std::cout << "    BBox: (" << bbox.minX << "," << bbox.minY << "," << bbox.minZ 
                  << ") to (" << bbox.maxX << "," << bbox.maxY << "," << bbox.maxZ << ")" << std::endl;
        std::cout << "    Center: (" << center.x << "," << center.y << "," << center.z << ")" << std::endl;
        std::cout << "    Radius: " << radius << std::endl;
        
        m_camera->frameObject(center, radius);
        
        std::cout << "  Camera after framing:" << std::endl;
        std::cout << "    Target: (" << m_camera->getTarget().x << "," << m_camera->getTarget().y << "," << m_camera->getTarget().z << ")" << std::endl;
        std::cout << "    Distance: " << m_camera->getDistance() << std::endl;
    }
    // Frame embryo if in cell mode
    else if (m_embryo && !m_embryo->getCells().empty()) {
        // Calculate bounding sphere of all cells
        const auto& cells = m_embryo->getCells();
        glm::vec3 minPos(FLT_MAX), maxPos(-FLT_MAX);
        
        for (const auto& cell : cells) {
            const auto& pos = cell->getPosition();
            minPos = glm::min(minPos, glm::vec3(pos.x, pos.y, pos.z));
            maxPos = glm::max(maxPos, glm::vec3(pos.x, pos.y, pos.z));
        }
        
        glm::vec3 center = (minPos + maxPos) * 0.5f;
        float radius = glm::length(maxPos - minPos) * 0.5f;
        
        std::cout << "  Framing embryo with " << cells.size() << " cells:" << std::endl;
        std::cout << "    Center: (" << center.x << "," << center.y << "," << center.z << ")" << std::endl;
        std::cout << "    Radius: " << radius << std::endl;
        
        m_camera->frameObject(center, std::max(radius, 0.1f));
    }
    // Default: frame origin
    else {
        std::cout << "  No mesh/embryo, framing origin" << std::endl;
        m_camera->frameObject(glm::vec3(0.0f), 2.0f);
    }
}

} // namespace PhenoLab
