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
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <optional>
#include <cstdint>
#include "renderer/MeshBuilder.h"

// Forward declarations
namespace phenolab {
    class OrbitCamera;
    class InputManager;
    class Shader;
    class GLMesh;
    struct RayHit;
    class Embryo;
    class Cell;
}

namespace PhenoLab {

/**
 * @brief Modes de visualisation du viewport
 */
enum class ViewportMode {
    Organism,      // Rendu final avec skin
    Cells,         // Afficher cellules individuelles comme sphères
    Morphogens,    // Overlay de concentration de morphogènes
    Axes,          // Afficher axes AP/DV/LR
    Wireframe      // Mode wireframe (peut se combiner avec autres modes)
};

/**
 * @brief Viewport 3D OpenGL pour afficher les créatures Evo-Devo
 * 
 * Supporte plusieurs modes de visualisation:
 * - Organism: Rendu final avec skin (marching cubes)
 * - Cells: Visualisation des cellules individuelles
 * - Morphogens: Heatmap des concentrations
 * - Axes: Affichage des axes de développement
 * 
 * Intègre picking de cellules avec informations détaillées Evo-Devo.
 */
class Viewport3D {
public:
    /**
     * @brief Informations de picking pour cellules Evo-Devo
     */
    struct CellPickInfo {
        int cellIndex;
        std::string cellType;
        glm::vec3 position;
        std::map<std::string, float> morphogenConcentrations;
        std::vector<int> neighborIndices;
        
        CellPickInfo() : cellIndex(-1) {}
    };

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

    /**
     * @brief Obtenir la caméra orbitale
     */
    phenolab::OrbitCamera* getCamera() { return m_camera.get(); }

    /**
     * @brief Obtenir le gestionnaire d'input
     */
    phenolab::InputManager* getInputManager() { return m_inputManager.get(); }

    /**
     * @brief Activer/désactiver le panneau de debug caméra
     */
    void setShowCameraDebug(bool show) { m_showCameraDebug = show; }

    /**
     * @brief Vérifier si le panneau de debug est affiché
     */
    bool isShowingCameraDebug() const { return m_showCameraDebug; }

    /**
     * @brief Traiter les événements d'input GLFW
     * @param window Fenêtre GLFW
     */
    void handleInput(GLFWwindow* window);

    /**
     * @brief Vérifier si un objet est survolé par la souris
     */
    bool isObjectHovered() const { return m_hoveredObject; }

    /**
     * @brief Vérifier si un objet est sélectionné
     */
    bool isObjectSelected() const { return m_selectedObject; }

    /**
     * @brief Désélectionner l'objet actuel
     */
    void deselectObject() { m_selectedObject = false; }

    /**
     * @brief Effectuer un test de picking à la position de la souris
     * @param mouseX Position X de la souris
     * @param mouseY Position Y de la souris
     * @return RayHit avec informations sur l'objet touché (ou invalid)
     */
    phenolab::RayHit performPicking(float mouseX, float mouseY);

    /**
     * @brief Définir le mesh généré à afficher (Phase 7.5)
     * @param mesh Mesh généré depuis le génome
     * @param bbox Bounding box du mesh pour auto-frame
     * @param autoFrame Si true, cadre automatiquement la caméra sur le mesh
     */
    void setGeneratedMesh(phenolab::GLMesh&& mesh, const phenolab::BoundingBox& bbox, bool autoFrame = true);

    /**
     * @brief Définir les données du mesh à uploader (appel différé)
     * @param vertices Vertices du mesh
     * @param indices Indices du mesh
     * @param bbox Bounding box pour auto-frame
     * @param autoFrame Si true, cadre automatiquement la caméra
     */
    void setGeneratedMeshData(const std::vector<phenolab::Vertex>& vertices,
                               const std::vector<uint32_t>& indices,
                               const phenolab::BoundingBox& bbox,
                               bool autoFrame = true);

    /**
     * @brief Vérifier si un mesh généré est actuellement affiché
     */
    bool hasGeneratedMesh() const { return m_generatedMesh != nullptr; }

    /**
     * @brief Effacer le mesh généré et revenir au cube de test
     */
    void clearGeneratedMesh();
    
    /**
     * @brief Centrer la caméra sur le mesh actuel
     */
    void frameMesh();
    
    // ===== FONCTIONNALITÉS EVO-DEVO (Phase 3.2) =====
    
    /**
     * @brief Définir le mode de visualisation
     */
    void setViewportMode(ViewportMode mode);
    ViewportMode getViewportMode() const { return m_viewportMode; }
    
    /**
     * @brief Activer/désactiver les options de rendu
     */
    void setShowWireframe(bool show);
    void setShowNormals(bool show);
    void setShowBoundingBox(bool show);
    void setShowAxes(bool show);
    void setShowEmbryoGrid(bool show);
    
    bool isShowingWireframe() const { return m_showWireframe; }
    bool isShowingNormals() const { return m_showNormals; }
    bool isShowingBoundingBox() const { return m_showBoundingBox; }
    bool isShowingAxes() const { return m_showAxes; }
    bool isShowingEmbryoGrid() const { return m_showEmbryoGrid; }
    
    /**
     * @brief Définir l'embryon pour visualisation cellulaire
     */
    void setEmbryo(const phenolab::Embryo* embryo);
    const phenolab::Embryo* getEmbryo() const { return m_embryo; }
    
    /**
     * @brief Picking de cellule avec informations Evo-Devo
     */
    std::optional<CellPickInfo> pickCell(float mouseX, float mouseY);
    const std::optional<CellPickInfo>& getPickedCellInfo() const { return m_pickedCellInfo; }
    
    /**
     * @brief Réglages d'éclairage
     */
    void setLightIntensity(float intensity);
    void setAmbientLight(float ambient);
    float getLightIntensity() const { return m_lightIntensity; }
    float getAmbientLight() const { return m_ambientLight; }
    
    /**
     * @brief Paramètres de visualisation morphogènes
     */
    void setMorphogenToVisualize(const std::string& name) { m_selectedMorphogen = name; }
    const std::string& getSelectedMorphogen() const { return m_selectedMorphogen; }
    void setMorphogenOpacity(float opacity);
    float getMorphogenOpacity() const { return m_morphogenOpacity; }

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
     * @brief Dessiner un cube de test avec shaders modernes
     */
    void drawTestCube();
    
    /**
     * @brief Dessiner les cellules individuelles (mode Cells)
     */
    void drawCells();
    
    /**
     * @brief Dessiner les axes de développement (mode Axes)
     */
    void drawDevelopmentAxes();
    
    /**
     * @brief Dessiner la grille embryonnaire
     */
    void drawEmbryoGrid();
    
    /**
     * @brief Dessiner la bounding box
     */
    void drawBoundingBox();
    
    /**
     * @brief Dessiner les normales (debug)
     */
    void drawNormals();
    
    /**
     * @brief Dessiner le mesh en wireframe
     */
    void drawWireframe();
    
    /**
     * @brief Dessiner heatmap de morphogènes
     */
    void drawMorphogenHeatmap();

    /**
     * @brief Afficher le panneau de debug de la caméra
     */
    void renderCameraDebugPanel();
    
    /**
     * @brief Afficher le panneau de contrôles de visualisation
     */
    void renderVisualizationControls();
    
    /**
     * @brief Afficher les informations de la cellule pickée
     */
    void renderCellInfoPanel();

    /**
     * @brief Configurer les callbacks InputManager → OrbitCamera
     */
    void setupInputCallbacks();

    /**
     * @brief Initialiser les shaders et géométrie de test
     */
    void initializeRenderResources();

    /**
     * @brief Calculer et uploader les matrices MVP vers les shaders
     */
    void updateShaderMatrices();

    /**
     * @brief Mettre à jour l'état de hover basé sur la position de la souris
     */
    void updateHoverState();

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
    bool m_showCameraDebug;

    // Camera et input
    std::unique_ptr<phenolab::OrbitCamera> m_camera;
    std::unique_ptr<phenolab::InputManager> m_inputManager;

    // État de l'input
    bool m_isHovered;
    glm::vec2 m_lastMousePos;

    // Rendering resources
    std::unique_ptr<phenolab::Shader> m_shader;
    std::unique_ptr<phenolab::GLMesh> m_testCubeMesh;
    std::unique_ptr<phenolab::GLMesh> m_generatedMesh;  // Phase 7.5: Generated creature mesh

    // Pending mesh upload (deferred to render context)
    struct PendingMeshUpload {
        std::vector<phenolab::Vertex> vertices;
        std::vector<uint32_t> indices;
        phenolab::BoundingBox bbox;
        bool autoFrame;
    };
    std::unique_ptr<PendingMeshUpload> m_pendingMeshUpload;
    phenolab::BoundingBox m_currentMeshBBox;  // Store bbox after upload

    // Matrices
    glm::mat4 m_modelMatrix;
    glm::mat4 m_viewMatrix;
    glm::mat4 m_projectionMatrix;

    // Picking state
    bool m_hoveredObject;   // Object under mouse cursor
    bool m_selectedObject;  // Object selected by click
    glm::vec2 m_currentMousePos;
    
    // ===== EVO-DEVO STATE (Phase 3.2) =====
    
    // Mode de visualisation
    ViewportMode m_viewportMode;
    
    // Options de rendu
    bool m_showWireframe;
    bool m_showNormals;
    bool m_showBoundingBox;
    bool m_showAxes;
    bool m_showEmbryoGrid;
    
    // Embryon pour visualisation cellulaire
    const phenolab::Embryo* m_embryo;
    
    // Informations de picking
    std::optional<CellPickInfo> m_pickedCellInfo;
    
    // Paramètres d'éclairage
    float m_lightIntensity;
    float m_ambientLight;
    
    // Visualisation morphogènes
    std::string m_selectedMorphogen;
    float m_morphogenOpacity;
    
    // Meshes pour visualisation cellulaire
    std::unique_ptr<phenolab::GLMesh> m_sphereMesh;  // Sphère pour représenter les cellules
    std::unique_ptr<phenolab::GLMesh> m_axisMesh;    // Mesh pour les axes de développement
};

} // namespace PhenoLab
