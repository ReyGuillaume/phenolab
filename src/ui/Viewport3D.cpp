#include "Viewport3D.h"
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
{
    createFramebuffer(m_width, m_height);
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
        
        ImGui::EndChild();
    }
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

} // namespace PhenoLab
