#include "renderer/GLMesh.h"

// Utiliser OpenGL directement (headers système)
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl3.h>
#else
#include <GL/gl.h>
#endif

#include <iostream>
#include <utility>

namespace phenolab {

GLMesh::GLMesh()
    : vao_(0)
    , vbo_(0)
    , ebo_(0)
    , vertexCount_(0)
    , indexCount_(0)
{
}

GLMesh::GLMesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices)
    : GLMesh()
{
    upload(vertices, indices);
}

GLMesh::~GLMesh() {
    cleanup();
}

GLMesh::GLMesh(GLMesh&& other) noexcept
    : vao_(other.vao_)
    , vbo_(other.vbo_)
    , ebo_(other.ebo_)
    , vertexCount_(other.vertexCount_)
    , indexCount_(other.indexCount_)
{
    // Invalider les buffers de l'objet source
    other.vao_ = 0;
    other.vbo_ = 0;
    other.ebo_ = 0;
    other.vertexCount_ = 0;
    other.indexCount_ = 0;
}

GLMesh& GLMesh::operator=(GLMesh&& other) noexcept {
    if (this != &other) {
        // Libérer les anciens buffers
        cleanup();

        // Transférer ownership
        vao_ = other.vao_;
        vbo_ = other.vbo_;
        ebo_ = other.ebo_;
        vertexCount_ = other.vertexCount_;
        indexCount_ = other.indexCount_;

        // Invalider source
        other.vao_ = 0;
        other.vbo_ = 0;
        other.ebo_ = 0;
        other.vertexCount_ = 0;
        other.indexCount_ = 0;
    }
    return *this;
}

void GLMesh::upload(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices) {
    if (vertices.empty() || indices.empty()) {
        std::cerr << "GLMesh::upload() - Warning: empty vertices or indices" << std::endl;
        return;
    }

    vertexCount_ = vertices.size();
    indexCount_ = indices.size();

    // Si les buffers n'existent pas encore, les créer
    if (vao_ == 0) {
        glGenVertexArrays(1, &vao_);
        glGenBuffers(1, &vbo_);
        glGenBuffers(1, &ebo_);
        std::cout << "GLMesh: Created VAO=" << vao_ << ", VBO=" << vbo_ << ", EBO=" << ebo_ << std::endl;
    }

    // Bind VAO (capture tout le state suivant)
    glBindVertexArray(vao_);

    // Upload VBO (vertex data)
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, 
                 vertices.size() * sizeof(Vertex), 
                 vertices.data(), 
                 GL_STATIC_DRAW);

    // Upload EBO (index data)
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 
                 indices.size() * sizeof(uint32_t), 
                 indices.data(), 
                 GL_STATIC_DRAW);

    // Configurer les vertex attributes
    setupVertexAttributes();

    // Unbind pour éviter modifications accidentelles
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    // Vérifier erreurs OpenGL
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cerr << "GLMesh::upload() - OpenGL error: 0x" << std::hex << error << std::dec << std::endl;
        std::cerr << "  VAO=" << vao_ << ", VBO=" << vbo_ << ", EBO=" << ebo_ 
                  << ", vertices=" << vertexCount_ << ", indices=" << indexCount_ << std::endl;
    } else {
        std::cout << "GLMesh::upload() - Success! VAO=" << vao_ << ", vertices=" << vertexCount_ 
                  << ", indices=" << indexCount_ << std::endl;
    }
}

void GLMesh::setupVertexAttributes() {
    // Stride = taille totale d'un vertex (44 bytes)
    const GLsizei stride = sizeof(Vertex);

    // Attribute 0: Position (vec3)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, 
                          reinterpret_cast<void*>(offsetof(Vertex, position)));

    // Attribute 1: Normal (vec3)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, 
                          reinterpret_cast<void*>(offsetof(Vertex, normal)));

    // Attribute 2: Color (vec3)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, 
                          reinterpret_cast<void*>(offsetof(Vertex, color)));

    // Attribute 3: Material (vec2 : roughness, metallic)
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, 
                          reinterpret_cast<void*>(offsetof(Vertex, material)));
}

void GLMesh::bind() const {
    if (vao_ == 0) {
        std::cerr << "GLMesh::bind() - Warning: VAO not uploaded" << std::endl;
        return;
    }
    glBindVertexArray(vao_);
}

void GLMesh::unbind() const {
    glBindVertexArray(0);
}

void GLMesh::draw() const {
    if (vao_ == 0 || indexCount_ == 0) {
        std::cerr << "GLMesh::draw() - Warning: no data to draw" << std::endl;
        return;
    }

    // Le VAO doit être bindé avant d'appeler draw()
    // (normalement fait par l'appelant via bind())
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount_), GL_UNSIGNED_INT, nullptr);

    // Vérifier erreurs
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cerr << "GLMesh::draw() - OpenGL error: 0x" << std::hex << error << std::dec << std::endl;
    }
}

void GLMesh::cleanup() {
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (ebo_ != 0) {
        glDeleteBuffers(1, &ebo_);
        ebo_ = 0;
    }
    vertexCount_ = 0;
    indexCount_ = 0;
}

} // namespace phenolab
