#include "Viewport3D.h"
#include "renderer/OrbitCamera.h"
#include "renderer/InputManager.h"
#include <imgui.h>
#include <iostream>
#include <cmath>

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
{
    createFramebuffer(m_width, m_height);
    setupInputCallbacks();
    std::cout << "Viewport3D créé (" << m_width << "x" << m_height << ")" << std::endl;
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

        // Dessiner la grille si activée
        if (m_showGrid) {
            drawGrid();
        }

        // Dessiner un cube de test
        if (m_showTestCube) {
            drawTestCube();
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
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = (float)m_width / (float)m_height;
    // Projection perspective simple
    float fov = 45.0f;
    float near = 0.1f;
    float far = 100.0f;
    float f = 1.0f / tanf(fov * 0.5f * 3.14159f / 180.0f);
    glFrustum(-aspect * near / f, aspect * near / f, -near / f, near / f, near, far);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    // Vue de la caméra
    glTranslatef(0.0f, -2.0f, -8.0f);
    glRotatef(30.0f, 1.0f, 0.0f, 0.0f);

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
    // Dessiner un cube simple pour tester
    static float rotation = 0.0f;
    rotation += 0.5f;

    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    glRotatef(rotation, 0.0f, 1.0f, 0.0f);

    // Cube avec faces colorées
    glBegin(GL_QUADS);
    
    // Face avant (rouge)
    glColor3f(1.0f, 0.3f, 0.3f);
    glVertex3f(-0.5f, -0.5f,  0.5f);
    glVertex3f( 0.5f, -0.5f,  0.5f);
    glVertex3f( 0.5f,  0.5f,  0.5f);
    glVertex3f(-0.5f,  0.5f,  0.5f);
    
    // Face arrière (vert)
    glColor3f(0.3f, 1.0f, 0.3f);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f,  0.5f, -0.5f);
    glVertex3f( 0.5f,  0.5f, -0.5f);
    glVertex3f( 0.5f, -0.5f, -0.5f);
    
    // Face haut (bleu)
    glColor3f(0.3f, 0.3f, 1.0f);
    glVertex3f(-0.5f,  0.5f, -0.5f);
    glVertex3f(-0.5f,  0.5f,  0.5f);
    glVertex3f( 0.5f,  0.5f,  0.5f);
    glVertex3f( 0.5f,  0.5f, -0.5f);
    
    // Face bas (jaune)
    glColor3f(1.0f, 1.0f, 0.3f);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f( 0.5f, -0.5f, -0.5f);
    glVertex3f( 0.5f, -0.5f,  0.5f);
    glVertex3f(-0.5f, -0.5f,  0.5f);
    
    // Face droite (cyan)
    glColor3f(0.3f, 1.0f, 1.0f);
    glVertex3f( 0.5f, -0.5f, -0.5f);
    glVertex3f( 0.5f,  0.5f, -0.5f);
    glVertex3f( 0.5f,  0.5f,  0.5f);
    glVertex3f( 0.5f, -0.5f,  0.5f);
    
    // Face gauche (magenta)
    glColor3f(1.0f, 0.3f, 1.0f);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f, -0.5f,  0.5f);
    glVertex3f(-0.5f,  0.5f,  0.5f);
    glVertex3f(-0.5f,  0.5f, -0.5f);
    
    glEnd();

    glPopMatrix();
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

        // Boutons souris
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            bool shift = ImGui::GetIO().KeyShift;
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

} // namespace PhenoLab
