#include "renderer/MeshBuilder.h"
#include <sstream>
#include <iomanip>

namespace phenolab {

void MeshBuilder::convertPhenotypeToVertices(const PhenoLab::Phenotype& phenotype,
                                              std::vector<Vertex>& outVertices,
                                              std::vector<uint32_t>& outIndices) {
    const auto& vertices = phenotype.vertices();
    const auto& normals = phenotype.normals();
    const auto& colors = phenotype.colors();
    const auto& indices = phenotype.indices();
    const auto& roughness = phenotype.roughness();
    const auto& metallic = phenotype.metallic();

    size_t vertexCount = vertices.size();
    
    outVertices.clear();
    outIndices.clear();
    
    if (vertexCount == 0 || indices.empty()) {
        return;
    }

    // Convertir en format interleaved Vertex
    outVertices.reserve(vertexCount);

    for (size_t i = 0; i < vertexCount; ++i) {
        Vertex v;
        
        // Position
        v.position[0] = static_cast<float>(vertices[i].x);
        v.position[1] = static_cast<float>(vertices[i].y);
        v.position[2] = static_cast<float>(vertices[i].z);

        // Normal (avec fallback si absent)
        if (i < normals.size()) {
            v.normal[0] = static_cast<float>(normals[i].x);
            v.normal[1] = static_cast<float>(normals[i].y);
            v.normal[2] = static_cast<float>(normals[i].z);
        } else {
            // Normal par défaut (up)
            v.normal[0] = 0.0f;
            v.normal[1] = 1.0f;
            v.normal[2] = 0.0f;
        }

        // Color (avec fallback si absent)
        if (i < colors.size()) {
            v.color[0] = static_cast<float>(colors[i].x);
            v.color[1] = static_cast<float>(colors[i].y);
            v.color[2] = static_cast<float>(colors[i].z);
        } else {
            // Couleur par défaut (gris moyen)
            v.color[0] = 0.5f;
            v.color[1] = 0.5f;
            v.color[2] = 0.5f;
        }

        // Material properties (avec fallback si absent)
        if (i < roughness.size() && i < metallic.size()) {
            v.material[0] = static_cast<float>(roughness[i]);
            v.material[1] = static_cast<float>(metallic[i]);
        } else {
            // Material par défaut (non-métallique, moyennement rugueux)
            v.material[0] = 0.5f; // roughness
            v.material[1] = 0.0f; // metallic
        }

        outVertices.push_back(v);
    }
    
    outIndices = indices;
}

GLMesh MeshBuilder::buildFromPhenotype(const PhenoLab::Phenotype& phenotype) {
    // Validation préalable
    validate(phenotype);

    std::vector<Vertex> glVertices;
    std::vector<uint32_t> glIndices;
    
    convertPhenotypeToVertices(phenotype, glVertices, glIndices);
    
    if (glVertices.empty() || glIndices.empty()) {
        std::cerr << "MeshBuilder: Warning - empty phenotype, creating empty GLMesh" << std::endl;
        return GLMesh();
    }

    // Calculer bounding box
    BoundingBox bbox = calculateBoundingBox(phenotype);

    // Logger statistiques
    logStatistics(glVertices.size(), glIndices.size(), bbox);

    // Créer GLMesh avec move semantics
    return GLMesh(glVertices, glIndices);
}

BoundingBox MeshBuilder::calculateBoundingBox(const PhenoLab::Phenotype& phenotype) {
    BoundingBox bbox;
    
    const auto& vertices = phenotype.vertices();
    for (const auto& v : vertices) {
        bbox.extend(
            static_cast<float>(v.x),
            static_cast<float>(v.y),
            static_cast<float>(v.z)
        );
    }

    return bbox;
}

bool MeshBuilder::validate(const PhenoLab::Phenotype& phenotype) {
    const auto& vertices = phenotype.vertices();
    const auto& normals = phenotype.normals();
    const auto& colors = phenotype.colors();
    const auto& indices = phenotype.indices();
    const auto& roughness = phenotype.roughness();
    const auto& metallic = phenotype.metallic();

    size_t vertexCount = vertices.size();

    // Vérifier que les vertices ne sont pas vides
    if (vertexCount == 0) {
        // Ce n'est pas une erreur, juste un phenotype vide
        return true;
    }

    // Vérifier que les indices ne sont pas vides
    if (indices.empty()) {
        std::cerr << "MeshBuilder::validate() - Warning: no indices (empty mesh)" << std::endl;
        return true;
    }

    // Vérifier que le nombre d'indices est multiple de 3 (triangles)
    if (indices.size() % 3 != 0) {
        std::ostringstream oss;
        oss << "MeshBuilder::validate() - Invalid index count: " << indices.size()
            << " (must be multiple of 3 for triangles)";
        throw std::runtime_error(oss.str());
    }

    // Vérifier que tous les indices sont dans bounds
    for (size_t i = 0; i < indices.size(); ++i) {
        uint32_t idx = indices[i];
        if (idx >= vertexCount) {
            std::ostringstream oss;
            oss << "MeshBuilder::validate() - Index out of bounds at position " << i
                << ": index=" << idx << ", vertexCount=" << vertexCount;
            throw std::runtime_error(oss.str());
        }
    }

    // Vérifier vertices (pas de NaN/Inf)
    for (size_t i = 0; i < vertexCount; ++i) {
        const auto& v = vertices[i];
        if (!isFinite(v.x) || !isFinite(v.y) || !isFinite(v.z)) {
            std::ostringstream oss;
            oss << "MeshBuilder::validate() - Invalid vertex at index " << i
                << ": (" << v.x << ", " << v.y << ", " << v.z << ")";
            throw std::runtime_error(oss.str());
        }
    }

    // Vérifier normals (normalisées, pas de NaN/Inf)
    for (size_t i = 0; i < normals.size(); ++i) {
        const auto& n = normals[i];
        if (!isFinite(n.x) || !isFinite(n.y) || !isFinite(n.z)) {
            std::ostringstream oss;
            oss << "MeshBuilder::validate() - Invalid normal at index " << i
                << ": (" << n.x << ", " << n.y << ", " << n.z << ")";
            throw std::runtime_error(oss.str());
        }
        
        // Vérifier normalisation (avec tolérance élevée car parfois les normales
        // peuvent être légèrement dénormalisées après les transformations)
        if (!isNormalValid(n.x, n.y, n.z, 0.1)) {
            std::cerr << "MeshBuilder::validate() - Warning: normal at index " << i
                      << " not normalized: (" << n.x << ", " << n.y << ", " << n.z << ")" << std::endl;
        }
    }

    // Vérifier colors (dans range [0,1])
    for (size_t i = 0; i < colors.size(); ++i) {
        const auto& c = colors[i];
        if (!isFinite(c.x) || !isFinite(c.y) || !isFinite(c.z)) {
            std::ostringstream oss;
            oss << "MeshBuilder::validate() - Invalid color at index " << i
                << ": (" << c.x << ", " << c.y << ", " << c.z << ")";
            throw std::runtime_error(oss.str());
        }
        
        // Warning si hors range (mais pas erreur fatale, on clampera au rendu)
        if (c.x < 0.0 || c.x > 1.0 || c.y < 0.0 || c.y > 1.0 || c.z < 0.0 || c.z > 1.0) {
            std::cerr << "MeshBuilder::validate() - Warning: color at index " << i
                      << " out of range [0,1]: (" << c.x << ", " << c.y << ", " << c.z << ")" << std::endl;
        }
    }

    // Vérifier material properties (dans range [0,1])
    for (size_t i = 0; i < roughness.size(); ++i) {
        if (!isFinite(roughness[i]) || roughness[i] < 0.0 || roughness[i] > 1.0) {
            std::cerr << "MeshBuilder::validate() - Warning: roughness at index " << i
                      << " out of range [0,1]: " << roughness[i] << std::endl;
        }
    }
    
    for (size_t i = 0; i < metallic.size(); ++i) {
        if (!isFinite(metallic[i]) || metallic[i] < 0.0 || metallic[i] > 1.0) {
            std::cerr << "MeshBuilder::validate() - Warning: metallic at index " << i
                      << " out of range [0,1]: " << metallic[i] << std::endl;
        }
    }

    return true;
}

bool MeshBuilder::isNormalValid(double nx, double ny, double nz, double tolerance) {
    double length = std::sqrt(nx*nx + ny*ny + nz*nz);
    return length >= (1.0 - tolerance) && length <= (1.0 + tolerance);
}

bool MeshBuilder::isFinite(double value) {
    return !std::isnan(value) && !std::isinf(value);
}

void MeshBuilder::logStatistics(size_t vertexCount, size_t indexCount, const BoundingBox& bbox) {
    size_t triangleCount = indexCount / 3;
    size_t vertexMemory = vertexCount * sizeof(Vertex);
    size_t indexMemory = indexCount * sizeof(uint32_t);
    size_t totalMemory = vertexMemory + indexMemory;

    std::cout << "MeshBuilder: Mesh statistics:" << std::endl;
    std::cout << "  - Vertices: " << vertexCount << std::endl;
    std::cout << "  - Triangles: " << triangleCount << std::endl;
    std::cout << "  - Indices: " << indexCount << std::endl;
    std::cout << "  - Memory: " << std::fixed << std::setprecision(2)
              << (totalMemory / 1024.0) << " KB "
              << "(" << (vertexMemory / 1024.0) << " KB vertices + "
              << (indexMemory / 1024.0) << " KB indices)" << std::endl;

    if (bbox.isValid()) {
        float cx, cy, cz;
        bbox.getCenter(cx, cy, cz);
        std::cout << "  - Bounding box: "
                  << "[" << bbox.minX << ", " << bbox.minY << ", " << bbox.minZ << "] to "
                  << "[" << bbox.maxX << ", " << bbox.maxY << ", " << bbox.maxZ << "]" << std::endl;
        std::cout << "  - Center: (" << cx << ", " << cy << ", " << cz << ")" << std::endl;
        std::cout << "  - Radius: " << bbox.getRadius() << std::endl;
    } else {
        std::cout << "  - Bounding box: invalid (no vertices)" << std::endl;
    }
}

} // namespace phenolab
