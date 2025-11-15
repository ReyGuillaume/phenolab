/**
 * @file SimpleDeveloper.cpp
 * @brief Implémentation du SimpleDeveloper (Phase 4.1)
 */

#include "SimpleDeveloper.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace PhenoLab {

Phenotype SimpleDeveloper::develop(const Genome& genome) {
    Phenotype phenotype;
    
    // Générer géométrie pour chaque spine
    for (const auto& spine : genome.spines) {
        if (spine.nodes.size() < 2) {
            continue; // Besoin d'au moins 2 nodes pour un segment
        }
        
        // Générer segments entre nodes consécutifs
        for (size_t i = 0; i < spine.nodes.size() - 1; ++i) {
            const auto& node1 = spine.nodes[i];
            const auto& node2 = spine.nodes[i + 1];
            
            SpineSegment segment;
            segment.startPos = node1.pos;
            segment.endPos = node2.pos;
            segment.startRadius = node1.radius;
            segment.endRadius = node2.radius;
            
            Vec3 diff = node2.pos - node1.pos;
            segment.length = diff.length();
            segment.direction = diff.normalized();
            
            // Générer cylindre pour ce segment
            Phenotype cylinderMesh = generateCylinder(segment);
            
            // Fusionner avec phénotype principal
            phenotype.addMesh(cylinderMesh.vertices(),
                            cylinderMesh.normals(),
                            cylinderMesh.colors(),
                            cylinderMesh.indices());
        }
    }
    
    // Générer géométrie pour chaque attachment
    for (const auto& attachment : genome.attachments) {
        // Trouver le node parent dans les spines
        Vec3 parentPos = {0, 0, 0};
        bool foundParent = false;
        
        for (const auto& spine : genome.spines) {
            if (attachment.parentNode >= 0 && 
                attachment.parentNode < static_cast<int>(spine.nodes.size())) {
                parentPos = spine.nodes[attachment.parentNode].pos;
                foundParent = true;
                break;
            }
        }
        
        if (!foundParent) {
            continue; // Skip si parent introuvable
        }
        
        // Générer plan pour cet attachment
        Phenotype planeMesh = generatePlane(attachment, parentPos);
        
        // Fusionner avec phénotype principal
        phenotype.addMesh(planeMesh.vertices(),
                         planeMesh.normals(),
                         planeMesh.colors(),
                         planeMesh.indices());
    }
    
    return phenotype;
}

Phenotype SimpleDeveloper::generateCylinder(const SpineSegment& segment, int radialSegments) {
    Phenotype mesh;
    
    if (segment.length < 0.001) {
        return mesh; // Segment trop court, skip
    }
    
    std::vector<Vec3> vertices;
    std::vector<Vec3> normals;
    std::vector<Color> colors;
    std::vector<uint32_t> indices;
    
    // Générer cercle de base et cercle du haut
    // On a besoin d'un vecteur perpendiculaire à la direction
    Vec3 up = {0, 1, 0};
    if (std::abs(segment.direction.dot(up)) > 0.99) {
        up = {1, 0, 0}; // Si direction parallèle à Y, utiliser X
    }
    
    Vec3 right = segment.direction.cross(up).normalized();
    Vec3 forward = segment.direction.cross(right).normalized();
    
    // Générer vertices pour les deux cercles
    for (int i = 0; i <= radialSegments; ++i) {
        double angle = 2.0 * M_PI * i / radialSegments;
        double cosA = std::cos(angle);
        double sinA = std::sin(angle);
        
        Vec3 radialDir = right * cosA + forward * sinA;
        
        // Cercle du bas
        Vec3 v1 = segment.startPos + radialDir * segment.startRadius;
        vertices.push_back(v1);
        normals.push_back(radialDir);
        colors.push_back({0.5, 0.7, 0.3}); // Couleur verte par défaut
        
        // Cercle du haut
        Vec3 v2 = segment.endPos + radialDir * segment.endRadius;
        vertices.push_back(v2);
        normals.push_back(radialDir);
        colors.push_back({0.5, 0.7, 0.3});
    }
    
    // Générer triangles
    for (int i = 0; i < radialSegments; ++i) {
        uint32_t i0 = i * 2;
        uint32_t i1 = i0 + 1;
        uint32_t i2 = i0 + 2;
        uint32_t i3 = i0 + 3;
        
        // Premier triangle du quad
        indices.push_back(i0);
        indices.push_back(i2);
        indices.push_back(i1);
        
        // Second triangle du quad
        indices.push_back(i1);
        indices.push_back(i2);
        indices.push_back(i3);
    }
    
    mesh.addMesh(vertices, normals, colors, indices);
    return mesh;
}

Phenotype SimpleDeveloper::generatePlane(const Attachment& attachment, const Vec3& parentPos) {
    Phenotype mesh;
    
    std::vector<Vec3> vertices;
    std::vector<Vec3> normals;
    std::vector<Color> colors;
    std::vector<uint32_t> indices;
    
    // Orientation normalisée
    Vec3 dir = attachment.orientation;
    double len = dir.length();
    if (len < 0.001) {
        dir = {1, 0, 0}; // Direction par défaut
    } else {
        dir = dir * (1.0 / len);
    }
    
    // Créer base orthonormée
    Vec3 up = {0, 1, 0};
    if (std::abs(dir.dot(up)) > 0.99) {
        up = {0, 0, 1};
    }
    
    Vec3 right = dir.cross(up).normalized();
    Vec3 forward = dir.cross(right).normalized();
    
    // Dimensions du plan
    double width = attachment.size[0];
    double height = attachment.size[1];
    
    // Générer quad (2 triangles)
    Vec3 center = parentPos + dir * (width * 0.5);
    
    // 4 coins du quad
    Vec3 v0 = center - right * (width * 0.5) - forward * (height * 0.5);
    Vec3 v1 = center + right * (width * 0.5) - forward * (height * 0.5);
    Vec3 v2 = center + right * (width * 0.5) + forward * (height * 0.5);
    Vec3 v3 = center - right * (width * 0.5) + forward * (height * 0.5);
    
    vertices.push_back(v0);
    vertices.push_back(v1);
    vertices.push_back(v2);
    vertices.push_back(v3);
    
    // Normale perpendiculaire au plan
    Vec3 normal = right.cross(forward).normalized();
    for (int i = 0; i < 4; ++i) {
        normals.push_back(normal);
        colors.push_back({0.3, 0.7, 0.9}); // Couleur bleue par défaut
    }
    
    // Indices pour 2 triangles
    indices.push_back(0);
    indices.push_back(1);
    indices.push_back(2);
    
    indices.push_back(0);
    indices.push_back(2);
    indices.push_back(3);
    
    mesh.addMesh(vertices, normals, colors, indices);
    return mesh;
}

} // namespace PhenoLab
