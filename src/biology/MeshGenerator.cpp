/**
 * @file MeshGenerator.cpp
 * @brief Implémentation du générateur de mesh (Phase 2.4)
 */

#include "MeshGenerator.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <limits>

namespace phenolab {

// ============================================================================
// Main generation function
// ============================================================================

PhenoLab::Phenotype MeshGenerator::generateFromEmbryo(
    const Embryo& embryo,
    const GenomeEvo& genome
) {
    // Choisir l'algorithme selon le génome
    const std::string& algorithm = genome.render.algorithm;
    
    if (algorithm == "metaballs") {
        return generateWithMetaballs(embryo, genome);
    } else if (algorithm == "convex_hull") {
        return generateWithConvexHull(embryo, genome);
    } else {
        // Par défaut: metaballs
        return generateWithMetaballs(embryo, genome);
    }
}

// ============================================================================
// Metaballs implementation
// ============================================================================

PhenoLab::Phenotype MeshGenerator::generateWithMetaballs(
    const Embryo& embryo,
    const GenomeEvo& genome
) {
    PhenoLab::Phenotype phenotype;
    
    const auto& cells = embryo.getCells();
    
    if (cells.empty()) {
        return phenotype;  // Embryon vide
    }
    
    // Paramètres de génération
    const float skinThickness = genome.render.skinThickness;
    const int subdivisions = genome.render.subdivisions;
    const float threshold = 0.05f;  // Seuil d'isosurface
    
    // Calculer la bounding box
    Vec3 minBounds, maxBounds;
    computeBoundingBox(cells, minBounds, maxBounds);
    
    // Étendre légèrement pour inclure le skin
    float margin = skinThickness * 2.0f;
    minBounds.x -= margin;
    minBounds.y -= margin;
    minBounds.z -= margin;
    maxBounds.x += margin;
    maxBounds.y += margin;
    maxBounds.z += margin;
    
    // Calculer la taille des cubes de la grille
    Vec3 gridSize;
    gridSize.x = maxBounds.x - minBounds.x;
    gridSize.y = maxBounds.y - minBounds.y;
    gridSize.z = maxBounds.z - minBounds.z;
    
    float maxDim = std::max({gridSize.x, gridSize.y, gridSize.z});
    float cubeSize = maxDim / static_cast<float>(subdivisions);
    
    int nx = static_cast<int>(std::ceil(gridSize.x / cubeSize));
    int ny = static_cast<int>(std::ceil(gridSize.y / cubeSize));
    int nz = static_cast<int>(std::ceil(gridSize.z / cubeSize));
    
    // Vecteurs temporaires pour accumuler la géométrie
    std::vector<PhenoLab::Vec3> vertices;
    std::vector<uint32_t> indices;
    
    // Marching cubes sur toute la grille
    for (int iz = 0; iz < nz - 1; ++iz) {
        for (int iy = 0; iy < ny - 1; ++iy) {
            for (int ix = 0; ix < nx - 1; ++ix) {
                // Créer un cube
                GridCube cube;
                
                // Calculer les positions des 8 coins
                for (int i = 0; i < 8; ++i) {
                    int dx = (i & 1);
                    int dy = (i & 2) >> 1;
                    int dz = (i & 4) >> 2;
                    
                    cube.corners[i].x = minBounds.x + (ix + dx) * cubeSize;
                    cube.corners[i].y = minBounds.y + (iy + dy) * cubeSize;
                    cube.corners[i].z = minBounds.z + (iz + dz) * cubeSize;
                    
                    // Évaluer le champ métaball à ce coin
                    cube.values[i] = evaluateMetaballField(
                        cube.corners[i], 
                        cells, 
                        skinThickness
                    );
                }
                
                // Appliquer marching cubes sur ce cube
                marchCube(cube, threshold, vertices, indices);
            }
        }
    }
    
    if (vertices.empty()) {
        return phenotype;  // Aucune géométrie générée
    }
    
    // Calculer les normales
    std::vector<PhenoLab::Vec3> normals = computeNormals(vertices, indices);
    
    // Calculer les couleurs
    std::vector<PhenoLab::Color> colors;
    colors.reserve(vertices.size());
    
    for (const auto& vertex : vertices) {
        Vec3 pos(vertex.x, vertex.y, vertex.z);
        PhenoLab::Color color = interpolateColor(
            pos, 
            cells, 
            genome, 
            skinThickness * 2.0f
        );
        colors.push_back(color);
    }
    
    // Optimiser le mesh (optionnel)
    removeDuplicateVertices(vertices, normals, colors, indices);
    
    // Remplir le phenotype
    phenotype.addMesh(vertices, normals, colors, indices);
    
    // Ajouter les métadonnées Evo-Devo
    PhenoLab::Phenotype::EvoDevoMetadata metadata;
    metadata.genomeId = genome.meta.id;
    metadata.generation = genome.meta.generation;
    metadata.parents = genome.meta.parents;
    metadata.finalCellCount = embryo.getCellCount();
    metadata.developmentSteps = embryo.getCurrentStep();
    metadata.developmentTime = embryo.getCurrentTime();
    metadata.completedSuccessfully = true;
    phenotype.setEvoDevoMetadata(metadata);
    
    return phenotype;
}

// ============================================================================
// Convex hull implementation (simple placeholder)
// ============================================================================

PhenoLab::Phenotype MeshGenerator::generateWithConvexHull(
    const Embryo& embryo,
    const GenomeEvo& genome
) {
    // TODO: Implémenter un vrai algorithme de convex hull (Quickhull, etc.)
    // Pour l'instant, on utilise les métaballs
    return generateWithMetaballs(embryo, genome);
}

// ============================================================================
// Metaball field evaluation
// ============================================================================

float MeshGenerator::evaluateMetaballField(
    const Vec3& position,
    const std::vector<std::shared_ptr<Cell>>& cells,
    float radius
) {
    float field = 0.0f;
    float radiusSq = radius * radius;
    
    for (const auto& cell : cells) {
        const Vec3& cellPos = cell->getPosition();
        
        float dx = position.x - cellPos.x;
        float dy = position.y - cellPos.y;
        float dz = position.z - cellPos.z;
        float distSq = dx*dx + dy*dy + dz*dz;
        
        if (distSq < radiusSq * 4.0f) {  // Optimisation: skip cellules trop loin
            // Fonction métaball: f(r) = 1 / (1 + r²/R²)
            float normalizedDistSq = distSq / radiusSq;
            field += 1.0f / (1.0f + normalizedDistSq);
        }
    }
    
    return field;
}

// ============================================================================
// Marching cubes implementation
// ============================================================================

void MeshGenerator::marchCube(
    const GridCube& cube,
    float threshold,
    std::vector<PhenoLab::Vec3>& vertices,
    std::vector<uint32_t>& indices
) {
    // Déterminer la configuration du cube
    int cubeIndex = 0;
    for (int i = 0; i < 8; ++i) {
        if (cube.values[i] < threshold) {
            cubeIndex |= (1 << i);
        }
    }
    
    // Cube complètement dehors ou dedans
    if (edgeTable[cubeIndex] == 0) {
        return;
    }
    
    // Trouver les points d'intersection sur les arêtes
    PhenoLab::Vec3 vertList[12];
    
    if (edgeTable[cubeIndex] & 1) {
        float t = (threshold - cube.values[0]) / (cube.values[1] - cube.values[0]);
        Vec3 p = lerp(cube.corners[0], cube.corners[1], t);
        vertList[0] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 2) {
        float t = (threshold - cube.values[1]) / (cube.values[2] - cube.values[1]);
        Vec3 p = lerp(cube.corners[1], cube.corners[2], t);
        vertList[1] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 4) {
        float t = (threshold - cube.values[2]) / (cube.values[3] - cube.values[2]);
        Vec3 p = lerp(cube.corners[2], cube.corners[3], t);
        vertList[2] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 8) {
        float t = (threshold - cube.values[3]) / (cube.values[0] - cube.values[3]);
        Vec3 p = lerp(cube.corners[3], cube.corners[0], t);
        vertList[3] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 16) {
        float t = (threshold - cube.values[4]) / (cube.values[5] - cube.values[4]);
        Vec3 p = lerp(cube.corners[4], cube.corners[5], t);
        vertList[4] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 32) {
        float t = (threshold - cube.values[5]) / (cube.values[6] - cube.values[5]);
        Vec3 p = lerp(cube.corners[5], cube.corners[6], t);
        vertList[5] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 64) {
        float t = (threshold - cube.values[6]) / (cube.values[7] - cube.values[6]);
        Vec3 p = lerp(cube.corners[6], cube.corners[7], t);
        vertList[6] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 128) {
        float t = (threshold - cube.values[7]) / (cube.values[4] - cube.values[7]);
        Vec3 p = lerp(cube.corners[7], cube.corners[4], t);
        vertList[7] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 256) {
        float t = (threshold - cube.values[0]) / (cube.values[4] - cube.values[0]);
        Vec3 p = lerp(cube.corners[0], cube.corners[4], t);
        vertList[8] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 512) {
        float t = (threshold - cube.values[1]) / (cube.values[5] - cube.values[1]);
        Vec3 p = lerp(cube.corners[1], cube.corners[5], t);
        vertList[9] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 1024) {
        float t = (threshold - cube.values[2]) / (cube.values[6] - cube.values[2]);
        Vec3 p = lerp(cube.corners[2], cube.corners[6], t);
        vertList[10] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    if (edgeTable[cubeIndex] & 2048) {
        float t = (threshold - cube.values[3]) / (cube.values[7] - cube.values[3]);
        Vec3 p = lerp(cube.corners[3], cube.corners[7], t);
        vertList[11] = PhenoLab::Vec3(p.x, p.y, p.z);
    }
    
    // Créer les triangles
    for (int i = 0; triTable[cubeIndex][i] != -1; i += 3) {
        uint32_t baseIndex = static_cast<uint32_t>(vertices.size());
        
        vertices.push_back(vertList[triTable[cubeIndex][i]]);
        vertices.push_back(vertList[triTable[cubeIndex][i + 1]]);
        vertices.push_back(vertList[triTable[cubeIndex][i + 2]]);
        
        indices.push_back(baseIndex);
        indices.push_back(baseIndex + 1);
        indices.push_back(baseIndex + 2);
    }
}

// ============================================================================
// Bounding box computation
// ============================================================================

void MeshGenerator::computeBoundingBox(
    const std::vector<std::shared_ptr<Cell>>& cells,
    Vec3& minBounds,
    Vec3& maxBounds
) {
    if (cells.empty()) {
        minBounds = Vec3(0, 0, 0);
        maxBounds = Vec3(0, 0, 0);
        return;
    }
    
    minBounds = cells[0]->getPosition();
    maxBounds = minBounds;
    
    for (const auto& cell : cells) {
        const Vec3& pos = cell->getPosition();
        minBounds.x = std::min(minBounds.x, pos.x);
        minBounds.y = std::min(minBounds.y, pos.y);
        minBounds.z = std::min(minBounds.z, pos.z);
        maxBounds.x = std::max(maxBounds.x, pos.x);
        maxBounds.y = std::max(maxBounds.y, pos.y);
        maxBounds.z = std::max(maxBounds.z, pos.z);
    }
}

// ============================================================================
// Color and material helpers
// ============================================================================

PhenoLab::Color MeshGenerator::getCellColor(
    const std::string& cellType,
    const GenomeEvo& genome
) {
    auto it = genome.render.colors.find(cellType);
    if (it != genome.render.colors.end()) {
        const Color& c = it->second;
        return PhenoLab::Color(c.r, c.g, c.b);
    }
    
    // Couleur par défaut (gris)
    return PhenoLab::Color(0.8, 0.8, 0.8);
}

PhenoLab::Color MeshGenerator::interpolateColor(
    const Vec3& position,
    const std::vector<std::shared_ptr<Cell>>& cells,
    const GenomeEvo& genome,
    float influenceRadius
) {
    float totalWeight = 0.0f;
    float r = 0.0f, g = 0.0f, b = 0.0f;
    
    float radiusSq = influenceRadius * influenceRadius;
    
    for (const auto& cell : cells) {
        const Vec3& cellPos = cell->getPosition();
        
        float dx = position.x - cellPos.x;
        float dy = position.y - cellPos.y;
        float dz = position.z - cellPos.z;
        float distSq = dx*dx + dy*dy + dz*dz;
        
        if (distSq < radiusSq) {
            // Poids inversement proportionnel à la distance
            float weight = 1.0f / (1.0f + distSq / radiusSq);
            
            PhenoLab::Color cellColor = getCellColor(cell->getTypeString(), genome);
            
            r += cellColor.r * weight;
            g += cellColor.g * weight;
            b += cellColor.b * weight;
            totalWeight += weight;
        }
    }
    
    if (totalWeight > 0.0f) {
        r /= totalWeight;
        g /= totalWeight;
        b /= totalWeight;
    } else {
        // Pas de cellule proche, couleur par défaut
        r = g = b = 0.8f;
    }
    
    return PhenoLab::Color(r, g, b);
}

// ============================================================================
// Normal computation
// ============================================================================

std::vector<PhenoLab::Vec3> MeshGenerator::computeNormals(
    const std::vector<PhenoLab::Vec3>& vertices,
    const std::vector<uint32_t>& indices
) {
    std::vector<PhenoLab::Vec3> normals(vertices.size(), PhenoLab::Vec3(0, 0, 0));
    
    // Accumuler les normales des triangles adjacents
    for (size_t i = 0; i < indices.size(); i += 3) {
        uint32_t i0 = indices[i];
        uint32_t i1 = indices[i + 1];
        uint32_t i2 = indices[i + 2];
        
        const PhenoLab::Vec3& v0 = vertices[i0];
        const PhenoLab::Vec3& v1 = vertices[i1];
        const PhenoLab::Vec3& v2 = vertices[i2];
        
        PhenoLab::Vec3 normal = computeTriangleNormal(v0, v1, v2);
        
        normals[i0].x += normal.x;
        normals[i0].y += normal.y;
        normals[i0].z += normal.z;
        
        normals[i1].x += normal.x;
        normals[i1].y += normal.y;
        normals[i1].z += normal.z;
        
        normals[i2].x += normal.x;
        normals[i2].y += normal.y;
        normals[i2].z += normal.z;
    }
    
    // Normaliser
    for (auto& normal : normals) {
        float len = std::sqrt(normal.x * normal.x + 
                             normal.y * normal.y + 
                             normal.z * normal.z);
        if (len > 0.0001f) {
            normal.x /= len;
            normal.y /= len;
            normal.z /= len;
        } else {
            // Normal dégénéré, utiliser up par défaut
            normal.x = 0;
            normal.y = 1;
            normal.z = 0;
        }
    }
    
    return normals;
}

PhenoLab::Vec3 MeshGenerator::computeTriangleNormal(
    const PhenoLab::Vec3& v0,
    const PhenoLab::Vec3& v1,
    const PhenoLab::Vec3& v2
) {
    // Edge vectors
    PhenoLab::Vec3 edge1(v1.x - v0.x, v1.y - v0.y, v1.z - v0.z);
    PhenoLab::Vec3 edge2(v2.x - v0.x, v2.y - v0.y, v2.z - v0.z);
    
    // Cross product
    PhenoLab::Vec3 normal;
    normal.x = edge1.y * edge2.z - edge1.z * edge2.y;
    normal.y = edge1.z * edge2.x - edge1.x * edge2.z;
    normal.z = edge1.x * edge2.y - edge1.y * edge2.x;
    
    return normal;
}

// ============================================================================
// Mesh optimization
// ============================================================================

void MeshGenerator::removeDuplicateVertices(
    std::vector<PhenoLab::Vec3>& vertices,
    std::vector<PhenoLab::Vec3>& normals,
    std::vector<PhenoLab::Color>& colors,
    std::vector<uint32_t>& indices
) {
    const float epsilon = 0.0001f;
    
    std::vector<PhenoLab::Vec3> newVertices;
    std::vector<PhenoLab::Vec3> newNormals;
    std::vector<PhenoLab::Color> newColors;
    std::vector<uint32_t> remapTable(vertices.size());
    
    for (size_t i = 0; i < vertices.size(); ++i) {
        bool found = false;
        
        // Chercher un vertex identique déjà traité
        for (size_t j = 0; j < newVertices.size(); ++j) {
            float dx = vertices[i].x - newVertices[j].x;
            float dy = vertices[i].y - newVertices[j].y;
            float dz = vertices[i].z - newVertices[j].z;
            float distSq = dx*dx + dy*dy + dz*dz;
            
            if (distSq < epsilon * epsilon) {
                remapTable[i] = static_cast<uint32_t>(j);
                found = true;
                break;
            }
        }
        
        if (!found) {
            remapTable[i] = static_cast<uint32_t>(newVertices.size());
            newVertices.push_back(vertices[i]);
            newNormals.push_back(normals[i]);
            newColors.push_back(colors[i]);
        }
    }
    
    // Mettre à jour les indices
    for (auto& index : indices) {
        index = remapTable[index];
    }
    
    // Remplacer les vecteurs
    vertices = std::move(newVertices);
    normals = std::move(newNormals);
    colors = std::move(newColors);
}

void MeshGenerator::simplifyMesh(
    std::vector<PhenoLab::Vec3>& vertices,
    std::vector<uint32_t>& indices,
    float threshold
) {
    // TODO: Implémenter une vraie simplification (edge collapse, etc.)
    // Pour l'instant, on ne fait rien
}

// ============================================================================
// Math helpers
// ============================================================================

float MeshGenerator::length(const Vec3& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vec3 MeshGenerator::normalize(const Vec3& v) {
    float len = length(v);
    if (len > 0.0001f) {
        return Vec3(v.x / len, v.y / len, v.z / len);
    }
    return Vec3(0, 1, 0);
}

float MeshGenerator::dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 MeshGenerator::cross(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

Vec3 MeshGenerator::lerp(const Vec3& a, const Vec3& b, float t) {
    return Vec3(
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t
    );
}

// ============================================================================
// Marching cubes lookup tables
// ============================================================================

#include "MarchingCubesTables.inl"

} // namespace phenolab
