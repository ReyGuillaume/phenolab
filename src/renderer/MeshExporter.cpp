// MeshExporter.cpp - Phase 2.3 Implementation
#include "renderer/MeshExporter.h"
#include <cmath>
#include <fstream>
#include <sstream>

namespace phenolab {

bool Mesh::isValid() const {
    // Vérifier que les tailles sont cohérentes
    if (vertices.size() % 3 != 0) return false;
    if (normals.size() % 3 != 0) return false;
    if (colors.size() % 3 != 0) return false;
    if (indices.size() % 3 != 0) return false;
    
    size_t vertexCount = vertices.size() / 3;
    if (normals.size() / 3 != vertexCount) return false;
    if (colors.size() / 3 != vertexCount) return false;
    
    // Vérifier que les indices sont dans les limites
    for (unsigned int idx : indices) {
        if (idx >= vertexCount) return false;
    }
    
    return true;
}

MeshExporter::MeshExporter() = default;

void MeshExporter::normalize(float vec[3]) const {
    float len = std::sqrt(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
    if (len > 1e-6f) {
        vec[0] /= len;
        vec[1] /= len;
        vec[2] /= len;
    }
}

void MeshExporter::cross(const float a[3], const float b[3], float result[3]) const {
    result[0] = a[1] * b[2] - a[2] * b[1];
    result[1] = a[2] * b[0] - a[0] * b[2];
    result[2] = a[0] * b[1] - a[1] * b[0];
}

void MeshExporter::generateSphere(const float center[3], float radius, 
                                  const float color[3], Mesh &mesh) const {
    unsigned int baseIndex = static_cast<unsigned int>(mesh.vertices.size() / 3);
    
    // Générer une sphère UV avec resolution segments
    int segments = resolution_;
    int rings = resolution_ / 2;
    
    for (int ring = 0; ring <= rings; ++ring) {
        float phi = 3.14159f * ring / rings;
        float sinPhi = std::sin(phi);
        float cosPhi = std::cos(phi);
        
        for (int seg = 0; seg <= segments; ++seg) {
            float theta = 2.0f * 3.14159f * seg / segments;
            float sinTheta = std::sin(theta);
            float cosTheta = std::cos(theta);
            
            // Normal (aussi direction depuis le centre)
            float nx = cosTheta * sinPhi;
            float ny = cosPhi;
            float nz = sinTheta * sinPhi;
            
            // Position
            float x = center[0] + radius * nx;
            float y = center[1] + radius * ny;
            float z = center[2] + radius * nz;
            
            mesh.vertices.push_back(x);
            mesh.vertices.push_back(y);
            mesh.vertices.push_back(z);
            
            mesh.normals.push_back(nx);
            mesh.normals.push_back(ny);
            mesh.normals.push_back(nz);
            
            mesh.colors.push_back(color[0]);
            mesh.colors.push_back(color[1]);
            mesh.colors.push_back(color[2]);
        }
    }
    
    // Générer les indices
    for (int ring = 0; ring < rings; ++ring) {
        for (int seg = 0; seg < segments; ++seg) {
            unsigned int current = baseIndex + ring * (segments + 1) + seg;
            unsigned int next = current + segments + 1;
            
            // Triangle 1
            mesh.indices.push_back(current);
            mesh.indices.push_back(next);
            mesh.indices.push_back(current + 1);
            
            // Triangle 2
            mesh.indices.push_back(current + 1);
            mesh.indices.push_back(next);
            mesh.indices.push_back(next + 1);
        }
    }
}

void MeshExporter::generateCylinder(const float start[3], const float end[3],
                                   float radius, const float color[3], Mesh &mesh) const {
    unsigned int baseIndex = static_cast<unsigned int>(mesh.vertices.size() / 3);
    
    // Calculer la direction et la longueur
    float dir[3] = {
        end[0] - start[0],
        end[1] - start[1],
        end[2] - start[2]
    };
    
    float length = std::sqrt(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    if (length < 1e-6f) return; // Cylindre dégénéré
    
    dir[0] /= length;
    dir[1] /= length;
    dir[2] /= length;
    
    // Trouver un vecteur perpendiculaire
    float up[3] = {0.0f, 1.0f, 0.0f};
    if (std::abs(dir[1]) > 0.99f) {
        up[0] = 1.0f;
        up[1] = 0.0f;
        up[2] = 0.0f;
    }
    
    float right[3];
    cross(dir, up, right);
    normalize(right);
    
    float forward[3];
    cross(right, dir, forward);
    normalize(forward);
    
    int segments = resolution_;
    
    // Générer les vertices du cylindre
    for (int end_idx = 0; end_idx <= 1; ++end_idx) {
        float t = static_cast<float>(end_idx);
        float centerPos[3] = {
            start[0] + dir[0] * length * t,
            start[1] + dir[1] * length * t,
            start[2] + dir[2] * length * t
        };
        
        for (int seg = 0; seg <= segments; ++seg) {
            float theta = 2.0f * 3.14159f * seg / segments;
            float cosTheta = std::cos(theta);
            float sinTheta = std::sin(theta);
            
            // Normal radial
            float nx = right[0] * cosTheta + forward[0] * sinTheta;
            float ny = right[1] * cosTheta + forward[1] * sinTheta;
            float nz = right[2] * cosTheta + forward[2] * sinTheta;
            
            // Position
            float x = centerPos[0] + radius * nx;
            float y = centerPos[1] + radius * ny;
            float z = centerPos[2] + radius * nz;
            
            mesh.vertices.push_back(x);
            mesh.vertices.push_back(y);
            mesh.vertices.push_back(z);
            
            mesh.normals.push_back(nx);
            mesh.normals.push_back(ny);
            mesh.normals.push_back(nz);
            
            mesh.colors.push_back(color[0]);
            mesh.colors.push_back(color[1]);
            mesh.colors.push_back(color[2]);
        }
    }
    
    // Générer les indices
    for (int seg = 0; seg < segments; ++seg) {
        unsigned int current = baseIndex + seg;
        unsigned int next = baseIndex + seg + segments + 1;
        
        // Triangle 1
        mesh.indices.push_back(current);
        mesh.indices.push_back(next);
        mesh.indices.push_back(current + 1);
        
        // Triangle 2
        mesh.indices.push_back(current + 1);
        mesh.indices.push_back(next);
        mesh.indices.push_back(next + 1);
    }
}

Mesh MeshExporter::generateMesh(const Phenotype &phenotype) const {
    Mesh mesh;
    
    if (!phenotype.isValid()) {
        return mesh;
    }
    
    // Générer des sphères pour chaque nœud
    for (const auto& node : phenotype.nodes) {
        float radius = (node.scale[0] + node.scale[1] + node.scale[2]) / 3.0f;
        generateSphere(node.position, radius, node.color, mesh);
    }
    
    // Générer des cylindres pour chaque connexion
    for (const auto& conn : phenotype.connections) {
        if (conn.from >= 0 && conn.from < static_cast<int>(phenotype.nodes.size()) &&
            conn.to >= 0 && conn.to < static_cast<int>(phenotype.nodes.size())) {
            
            const auto& nodeFrom = phenotype.nodes[conn.from];
            const auto& nodeTo = phenotype.nodes[conn.to];
            
            float radius = (nodeFrom.scale[0] + nodeTo.scale[0]) / 6.0f; // Plus fin que les nœuds
            
            // Couleur moyenne
            float color[3] = {
                (nodeFrom.color[0] + nodeTo.color[0]) / 2.0f,
                (nodeFrom.color[1] + nodeTo.color[1]) / 2.0f,
                (nodeFrom.color[2] + nodeTo.color[2]) / 2.0f
            };
            
            generateCylinder(nodeFrom.position, nodeTo.position, radius, color, mesh);
        }
    }
    
    return mesh;
}

bool MeshExporter::exportToOBJ(const Mesh &mesh, const std::string &filename) const {
    if (!mesh.isValid()) {
        return false;
    }
    
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // En-tête
    file << "# OBJ file generated by PhenoLab\n";
    file << "# Vertices: " << mesh.getVertexCount() << "\n";
    file << "# Triangles: " << mesh.getTriangleCount() << "\n\n";
    
    // Écrire les vertices avec couleurs (commentaires pour compatibilité)
    size_t vertexCount = mesh.getVertexCount();
    for (size_t i = 0; i < vertexCount; ++i) {
        file << "v " 
             << mesh.vertices[i * 3 + 0] << " "
             << mesh.vertices[i * 3 + 1] << " "
             << mesh.vertices[i * 3 + 2];
        
        // Couleurs en commentaire (certains viewers les supportent)
        file << " # rgb " 
             << mesh.colors[i * 3 + 0] << " "
             << mesh.colors[i * 3 + 1] << " "
             << mesh.colors[i * 3 + 2];
        
        file << "\n";
    }
    
    file << "\n";
    
    // Écrire les normales
    for (size_t i = 0; i < vertexCount; ++i) {
        file << "vn " 
             << mesh.normals[i * 3 + 0] << " "
             << mesh.normals[i * 3 + 1] << " "
             << mesh.normals[i * 3 + 2] << "\n";
    }
    
    file << "\n";
    
    // Écrire les faces (indices OBJ commencent à 1)
    size_t triangleCount = mesh.getTriangleCount();
    for (size_t i = 0; i < triangleCount; ++i) {
        unsigned int i0 = mesh.indices[i * 3 + 0] + 1;
        unsigned int i1 = mesh.indices[i * 3 + 1] + 1;
        unsigned int i2 = mesh.indices[i * 3 + 2] + 1;
        
        // Format: f v1//vn1 v2//vn2 v3//vn3
        file << "f " << i0 << "//" << i0 << " "
                    << i1 << "//" << i1 << " "
                    << i2 << "//" << i2 << "\n";
    }
    
    file.close();
    return true;
}

bool MeshExporter::exportPhenotypeToOBJ(const Phenotype &phenotype, const std::string &filename) const {
    Mesh mesh = generateMesh(phenotype);
    return exportToOBJ(mesh, filename);
}

} // namespace phenolab
