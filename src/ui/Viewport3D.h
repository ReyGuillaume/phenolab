#pragma once

// Define GL_SILENCE_DEPRECATION before including OpenGL
#define GL_SILENCE_DEPRECATION

// Include GLFW which will include OpenGL headers
#include <GLFW/glfw3.h>

// Include OpenGL extension header for framebuffer functions on macOS
#ifdef __APPLE__
    #include <OpenGL/glext.h>
#endif

#include <glm/glm.hpp>

namespace PhenoLab {

/**
 * @brief Viewport 3D OpenGL pour afficher les créatures
 * 
 * Utilise un framebuffer OpenGL pour le rendu hors écran,
 * puis affiche la texture résultante dans un widget ImGui.
 */
class Viewport3D {
public:
    Viewport3D();
    ~Viewport3D();

    /**
     * @brief Afficher le viewport dans ImGui
     */
    void render();

    /**
     * @brief Obtenir la largeur actuelle du viewport
     */
    int getWidth() const { return m_width; }

    /**
     * @brief Obtenir la hauteur actuelle du viewport
     */
    int getHeight() const { return m_height; }

    /**
     * @brief Définir la couleur de fond
     */
    void setClearColor(float r, float g, float b, float a = 1.0f);

    /**
     * @brief Activer/désactiver l'affichage de la grille
     */
    void setShowGrid(bool show) { m_showGrid = show; }

private:
    /**
     * @brief Créer ou recréer le framebuffer
     */
    void createFramebuffer(int width, int height);

    /**
     * @brief Détruire le framebuffer
     */
    void destroyFramebuffer();

    /**
     * @brief Dessiner la grille de référence au sol
     */
    void drawGrid();

    /**
     * @brief Dessiner un cube de test
     */
    void drawTestCube();

    // Dimensions du viewport
    int m_width;
    int m_height;

    // Framebuffer OpenGL
    GLuint m_framebuffer;
    GLuint m_colorTexture;
    GLuint m_depthRenderbuffer;

    // Couleur de fond
    glm::vec4 m_clearColor;

    // Options d'affichage
    bool m_showGrid;
    bool m_showTestCube;
};

} // namespace PhenoLab
