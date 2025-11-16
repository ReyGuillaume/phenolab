#pragma once

#include <vector>
#include <cstdint>

namespace phenolab {

/**
 * @brief Structure représentant un vertex avec tous ses attributs
 * 
 * Layout mémoire optimisé pour OpenGL :
 * - Position (vec3) : 12 bytes
 * - Normal (vec3) : 12 bytes  
 * - Color (vec3) : 12 bytes
 * - Material (vec2) : 8 bytes (roughness, metallic)
 * Total : 44 bytes par vertex
 */
struct Vertex {
    float position[3];  // Attribute 0
    float normal[3];    // Attribute 1
    float color[3];     // Attribute 2
    float material[2];  // Attribute 3 (roughness, metallic)
};

/**
 * @brief Classe encapsulant les buffers OpenGL (VAO/VBO/EBO)
 * 
 * Gère l'upload, le binding et le rendu de géométrie 3D.
 * Utilise un layout interleaved pour optimiser les performances GPU.
 */
class GLMesh {
public:
    /**
     * @brief Constructeur par défaut (buffers non initialisés)
     */
    GLMesh();

    /**
     * @brief Constructeur avec données de géométrie
     * 
     * @param vertices Vertices interleaved (position, normal, color, material)
     * @param indices Indices de triangles
     */
    GLMesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);

    /**
     * @brief Destructeur - libère automatiquement les buffers OpenGL
     */
    ~GLMesh();

    // Interdire copie (buffers OpenGL non copiables)
    GLMesh(const GLMesh&) = delete;
    GLMesh& operator=(const GLMesh&) = delete;

    // Permettre move
    GLMesh(GLMesh&& other) noexcept;
    GLMesh& operator=(GLMesh&& other) noexcept;

    /**
     * @brief Upload les données vers le GPU
     * 
     * Crée les buffers OpenGL (VAO, VBO, EBO) et configure les vertex attributes.
     * Peut être appelé plusieurs fois pour mettre à jour la géométrie.
     * 
     * @param vertices Vertices interleaved
     * @param indices Indices de triangles
     */
    void upload(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);

    /**
     * @brief Bind le VAO pour le rendu
     * 
     * À appeler avant draw() pour activer ce mesh.
     */
    void bind() const;

    /**
     * @brief Unbind le VAO
     * 
     * Optionnel, mais recommandé pour éviter les modifications accidentelles.
     */
    void unbind() const;

    /**
     * @brief Dessine le mesh
     * 
     * Utilise glDrawElements avec les indices.
     * Le VAO doit être bindé avant l'appel (via bind()).
     */
    void draw() const;

    /**
     * @brief Vérifie si le mesh a des données uploadées
     */
    bool isUploaded() const { return vao_ != 0; }

    /**
     * @brief Récupère le nombre de vertices
     */
    size_t getVertexCount() const { return vertexCount_; }

    /**
     * @brief Récupère le nombre d'indices (= nb triangles × 3)
     */
    size_t getIndexCount() const { return indexCount_; }

private:
    /**
     * @brief Libère les buffers OpenGL
     */
    void cleanup();

    /**
     * @brief Configure les vertex attributes (layout)
     * 
     * Définit comment OpenGL doit interpréter le VBO :
     * - Attribute 0 : position (3 floats)
     * - Attribute 1 : normal (3 floats)
     * - Attribute 2 : color (3 floats)
     * - Attribute 3 : material (2 floats)
     */
    void setupVertexAttributes();

    uint32_t vao_;          // Vertex Array Object
    uint32_t vbo_;          // Vertex Buffer Object
    uint32_t ebo_;          // Element Buffer Object
    size_t vertexCount_;    // Nombre de vertices
    size_t indexCount_;     // Nombre d'indices
};

} // namespace phenolab
