/**
 * @file SimpleDeveloper.cpp
 * @brief Implémentation du SimpleDeveloper (Phases 4.1 & 4.2)
 */

#include "SimpleDeveloper.h"
#include <cmath>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace PhenoLab {

Phenotype SimpleDeveloper::develop(const Genome& genome) {
    Phenotype phenotype;
    
    // Générer géométrie pour chaque spine (Phase 4.2: utilise generateSpineGeometry pour support avancé)
    for (const auto& spine : genome.spines) {
        if (spine.nodes.size() < 2) {
            continue; // Besoin d'au moins 2 nodes pour un segment
        }
        
        // Utiliser la méthode avancée qui supporte courbure et branching
        Phenotype spineMesh = generateSpineGeometry(spine);
        phenotype.addMesh(spineMesh.vertices(),
                         spineMesh.normals(),
                         spineMesh.colors(),
                         spineMesh.indices());
    }
    
    // Générer géométrie pour chaque attachment (Phase 4.3: support avancé planar/cylindrical)
    for (const auto& attachment : genome.attachments) {
        // Trouver le node parent dans les spines
        Vec3 parentPos = {0, 0, 0};
        double parentRadius = 0.1;
        bool foundParent = false;
        
        for (const auto& spine : genome.spines) {
            if (findNodeInSpine(spine, attachment.parentNode, parentPos, parentRadius)) {
                foundParent = true;
                break;
            }
        }
        
        if (!foundParent) {
            continue; // Skip si parent introuvable
        }
        
        // Générer géométrie avancée pour cet attachment
        Phenotype attachmentMesh = generateAttachmentGeometry(attachment, parentPos, parentRadius);
        
        // Fusionner avec phénotype principal
        phenotype.addMesh(attachmentMesh.vertices(),
                         attachmentMesh.normals(),
                         attachmentMesh.colors(),
                         attachmentMesh.indices());
    }
    
    // Phase 4.4 : Appliquer l'influence des organizers sur la géométrie générée
    applyOrganizerInfluence(phenotype, genome);
    
    // Phase 4.5 : Appliquer les contraintes physiques (bend limits, rigidity scaling)
    applyPhysicalConstraints(phenotype, genome);
    
    // Phase 4.6 : Appliquer l'apparence (couleurs, matériaux)
    applyAppearance(phenotype, genome);
    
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

// ========== Phase 4.2 : Advanced Spine Geometry Implementation ==========

Phenotype SimpleDeveloper::generateSpineGeometry(const Spine& spine) {
    Phenotype phenotype;
    
    if (spine.nodes.size() < 2) {
        return phenotype; // Besoin d'au moins 2 nodes
    }
    
    const double curvatureSensitivity = spine.growthRules.curvatureSensitivity;
    const Color spineColor = spine.appearance.color;
    
    // Si pas de courbure, utiliser méthode simple (cylindres droits)
    if (curvatureSensitivity < 0.01) {
        for (size_t i = 0; i < spine.nodes.size() - 1; ++i) {
            SpineSegment segment;
            segment.startPos = spine.nodes[i].pos;
            segment.endPos = spine.nodes[i + 1].pos;
            segment.startRadius = spine.nodes[i].radius;
            segment.endRadius = spine.nodes[i + 1].radius;
            
            Vec3 diff = segment.endPos - segment.startPos;
            segment.length = diff.length();
            segment.direction = diff.normalized();
            
            Phenotype cylinderMesh = generateCylinder(segment);
            phenotype.addMesh(cylinderMesh.vertices(),
                            cylinderMesh.normals(),
                            cylinderMesh.colors(),
                            cylinderMesh.indices());
        }
        return phenotype;
    }
    
    // Génération avec courbure via Catmull-Rom
    std::vector<Vec3> curvePoints;
    std::vector<double> curveRadii;
    
    // Pour chaque paire de nodes consécutifs
    for (size_t i = 0; i < spine.nodes.size() - 1; ++i) {
        // Points de contrôle pour Catmull-Rom
        Vec3 p0 = (i == 0) ? spine.nodes[i].pos : spine.nodes[i - 1].pos;
        Vec3 p1 = spine.nodes[i].pos;
        Vec3 p2 = spine.nodes[i + 1].pos;
        Vec3 p3 = (i + 2 < spine.nodes.size()) ? spine.nodes[i + 2].pos : spine.nodes[i + 1].pos;
        
        double r1 = spine.nodes[i].radius;
        double r2 = spine.nodes[i + 1].radius;
        
        // Subdivision adaptative basée sur longueur du segment
        double segmentLength = (p2 - p1).length();
        int subdivisions = std::max(MIN_SUBDIVISION, 
                                   std::min(MAX_SUBDIVISION, 
                                          static_cast<int>(segmentLength * 10 * curvatureSensitivity)));
        
        // Interpoler le long de la courbe
        for (int j = 0; j < subdivisions; ++j) {
            double t = static_cast<double>(j) / subdivisions;
            Vec3 point = catmullRomInterpolate(p0, p1, p2, p3, t);
            double radius = r1 + (r2 - r1) * t;
            
            curvePoints.push_back(point);
            curveRadii.push_back(radius);
        }
    }
    
    // Ajouter le dernier point
    curvePoints.push_back(spine.nodes.back().pos);
    curveRadii.push_back(spine.nodes.back().radius);
    
    // Générer cylindre courbé
    Phenotype curvedMesh = generateCurvedCylinder(curvePoints, curveRadii, 8, spineColor);
    phenotype.addMesh(curvedMesh.vertices(),
                     curvedMesh.normals(),
                     curvedMesh.colors(),
                     curvedMesh.indices());
    
    // Générer branches si nécessaire
    if (spine.growthRules.branchingProbability > 0.0) {
        for (size_t i = 0; i < spine.nodes.size(); ++i) {
            std::vector<BranchSegment> branches = generateBranches(spine, i, 0);
            
            for (const auto& branch : branches) {
                if (branch.nodes.size() >= 2) {
                    // Générer géométrie pour cette branche
                    std::vector<Vec3> branchPoints;
                    std::vector<double> branchRadii;
                    
                    for (const auto& node : branch.nodes) {
                        branchPoints.push_back(node.pos);
                        branchRadii.push_back(node.radius);
                    }
                    
                    Phenotype branchMesh = generateCurvedCylinder(branchPoints, branchRadii, 6, spineColor);
                    phenotype.addMesh(branchMesh.vertices(),
                                    branchMesh.normals(),
                                    branchMesh.colors(),
                                    branchMesh.indices());
                }
            }
        }
    }
    
    return phenotype;
}

Vec3 SimpleDeveloper::catmullRomInterpolate(const Vec3& p0, const Vec3& p1, 
                                            const Vec3& p2, const Vec3& p3, 
                                            double t) const {
    double t2 = t * t;
    double t3 = t2 * t;
    
    // Formule de Catmull-Rom avec tension = 0.5
    Vec3 result = 0.5 * (
        (2.0 * p1) +
        (-p0 + p2) * t +
        (2.0 * p0 - 5.0 * p1 + 4.0 * p2 - p3) * t2 +
        (-p0 + 3.0 * p1 - 3.0 * p2 + p3) * t3
    );
    
    return result;
}

std::vector<BranchSegment> SimpleDeveloper::generateBranches(const Spine& spine, 
                                                             int nodeIndex, 
                                                             int depth) {
    std::vector<BranchSegment> branches;
    
    // Limite de profondeur de récursion
    if (depth >= MAX_BRANCH_DEPTH) {
        return branches;
    }
    
    // Vérifier la probabilité de branching
    const double branchProb = spine.growthRules.branchingProbability;
    double randomValue = static_cast<double>(rand()) / RAND_MAX;
    if (branchProb <= 0.0 || randomValue > branchProb) {
        return branches;
    }
    
    // Nombre de branches à créer
    int numBranches = 1;
    if (spine.growthRules.radialRepetition) {
        numBranches = 4; // 4 branches équiréparties par défaut
    }
    
    const Vec3& parentPos = spine.nodes[nodeIndex].pos;
    const double parentRadius = spine.nodes[nodeIndex].radius;
    
    // Direction du spine au node actuel
    Vec3 spineDirection = {0, 1, 0};
    if (nodeIndex + 1 < static_cast<int>(spine.nodes.size())) {
        spineDirection = (spine.nodes[nodeIndex + 1].pos - parentPos).normalized();
    } else if (nodeIndex > 0) {
        spineDirection = (parentPos - spine.nodes[nodeIndex - 1].pos).normalized();
    }
    
    // Range d'angle de branching
    double minAngle = spine.growthRules.branchingAngleRange[0] * M_PI / 180.0;
    double maxAngle = spine.growthRules.branchingAngleRange[1] * M_PI / 180.0;
    double branchAngle = minAngle + (maxAngle - minAngle) * (static_cast<double>(rand()) / RAND_MAX);
    
    // Créer les branches
    for (int i = 0; i < numBranches; ++i) {
        BranchSegment branch;
        branch.parentNodeIndex = nodeIndex;
        branch.depth = depth;
        branch.angle = branchAngle;
        
        // Angle azimutal pour répartition radiale
        double azimuth = (2.0 * M_PI * i) / numBranches;
        
        // Construire une base orthonormale
        Vec3 up = {0, 0, 1};
        if (std::abs(spineDirection.dot(up)) > 0.99) {
            up = {1, 0, 0};
        }
        Vec3 right = spineDirection.cross(up).normalized();
        Vec3 forward = spineDirection.cross(right).normalized();
        
        // Direction de la branche avec angle polaire et azimutal
        Vec3 radialDir = right * std::cos(azimuth) + forward * std::sin(azimuth);
        branch.branchDirection = (spineDirection * std::cos(branchAngle) + 
                                 radialDir * std::sin(branchAngle)).normalized();
        
        // Créer nodes pour la branche (version simplifiée: 2-3 nodes)
        double branchLength = 0.3 + 0.2 * (static_cast<double>(rand()) / RAND_MAX);
        double branchRadiusFactor = 0.6 + 0.2 * (static_cast<double>(rand()) / RAND_MAX);
        
        SpineNode node1;
        node1.pos = parentPos + branch.branchDirection * (branchLength * 0.5);
        node1.radius = parentRadius * branchRadiusFactor;
        
        SpineNode node2;
        node2.pos = parentPos + branch.branchDirection * branchLength;
        node2.radius = parentRadius * branchRadiusFactor * 0.7;
        
        branch.nodes.push_back(node1);
        branch.nodes.push_back(node2);
        
        branches.push_back(branch);
    }
    
    return branches;
}

Phenotype SimpleDeveloper::generateCurvedCylinder(const std::vector<Vec3>& points,
                                                  const std::vector<double>& radii,
                                                  int radialSegments,
                                                  const Color& color) {
    Phenotype mesh;
    
    if (points.size() < 2 || points.size() != radii.size()) {
        return mesh;
    }
    
    std::vector<Vec3> vertices;
    std::vector<Vec3> normals;
    std::vector<Color> colors;
    std::vector<uint32_t> indices;
    
    // Générer les cercles à chaque point de la courbe
    for (size_t i = 0; i < points.size(); ++i) {
        const Vec3& center = points[i];
        double radius = radii[i];
        
        // Calculer direction locale
        Vec3 tangent;
        if (i < points.size() - 1) {
            tangent = (points[i + 1] - center).normalized();
        } else {
            tangent = (center - points[i - 1]).normalized();
        }
        
        // Construire base orthonormale
        Vec3 up = {0, 1, 0};
        if (std::abs(tangent.dot(up)) > 0.99) {
            up = {1, 0, 0};
        }
        Vec3 right = tangent.cross(up).normalized();
        Vec3 forward = tangent.cross(right).normalized();
        
        // Générer cercle
        for (int j = 0; j < radialSegments; ++j) {
            double angle = (2.0 * M_PI * j) / radialSegments;
            Vec3 radialDir = right * std::cos(angle) + forward * std::sin(angle);
            
            Vec3 vertex = center + radialDir * radius;
            vertices.push_back(vertex);
            normals.push_back(radialDir); // Normal radiale
            colors.push_back(color);
        }
    }
    
    // Générer indices pour quads entre cercles consécutifs
    for (size_t i = 0; i < points.size() - 1; ++i) {
        for (int j = 0; j < radialSegments; ++j) {
            int next = (j + 1) % radialSegments;
            
            uint32_t i0 = i * radialSegments + j;
            uint32_t i1 = i * radialSegments + next;
            uint32_t i2 = (i + 1) * radialSegments + next;
            uint32_t i3 = (i + 1) * radialSegments + j;
            
            // Triangle 1
            indices.push_back(i0);
            indices.push_back(i1);
            indices.push_back(i2);
            
            // Triangle 2
            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }
    
    // Calculer normales lissées
    std::vector<Vec3> smoothNormals = calculateSmoothNormals(vertices, indices);
    
    mesh.addMesh(vertices, smoothNormals, colors, indices);
    return mesh;
}

std::vector<Vec3> SimpleDeveloper::calculateSmoothNormals(const std::vector<Vec3>& vertices,
                                                          const std::vector<uint32_t>& indices) const {
    std::vector<Vec3> normals(vertices.size(), Vec3{0, 0, 0});
    
    // Accumuler normales des faces adjacentes
    for (size_t i = 0; i < indices.size(); i += 3) {
        uint32_t i0 = indices[i];
        uint32_t i1 = indices[i + 1];
        uint32_t i2 = indices[i + 2];
        
        Vec3 v0 = vertices[i0];
        Vec3 v1 = vertices[i1];
        Vec3 v2 = vertices[i2];
        
        Vec3 edge1 = v1 - v0;
        Vec3 edge2 = v2 - v0;
        Vec3 faceNormal = edge1.cross(edge2);
        
        normals[i0] += faceNormal;
        normals[i1] += faceNormal;
        normals[i2] += faceNormal;
    }
    
    // Normaliser
    for (auto& normal : normals) {
        normal = normal.normalized();
    }
    
    return normals;
}

// ========== Phase 4.3 : Advanced Attachment Geometry Implementation ==========

Phenotype SimpleDeveloper::generateAttachmentGeometry(const Attachment& attachment,
                                                      const Vec3& parentNodePos,
                                                      double parentRadius) {
    Phenotype phenotype;
    
    // Position de base : parentNode + offset radial
    Vec3 orientation = attachment.orientation;
    if (orientation.length() < 0.001) {
        orientation = {1, 0, 0}; // Direction par défaut
    }
    orientation = orientation.normalized();
    
    // Position de l'attachment : sur la surface du spine parent
    Vec3 attachmentPos = parentNodePos + orientation * parentRadius;
    
    // Générer géométrie selon le type
    if (attachment.type == "cylindrical") {
        return generateCylindricalAttachment(attachment, attachmentPos, orientation);
    } else {
        // Type "planar" par défaut
        return generatePlanarAttachment(attachment, attachmentPos, orientation);
    }
}

Phenotype SimpleDeveloper::generatePlanarAttachment(const Attachment& attachment,
                                                    const Vec3& basePos,
                                                    const Vec3& orientation) {
    Phenotype mesh;
    
    std::vector<Vec3> vertices;
    std::vector<Vec3> normals;
    std::vector<Color> colors;
    std::vector<uint32_t> indices;
    
    // Dimensions de l'attachment
    double width = attachment.size[0];   // Largeur
    double height = attachment.size[1];  // Hauteur
    
    if (width < 0.001 || height < 0.001) {
        return mesh; // Dimensions invalides
    }
    
    // Construire base orthonormale
    // Le plan s'étend dans la direction de l'orientation (dir)
    // right et forward sont perpendiculaires et définissent le plan
    Vec3 dir = orientation.normalized();
    Vec3 up = {0, 1, 0};
    if (std::abs(dir.dot(up)) > 0.99) {
        up = {0, 0, 1};
    }
    Vec3 right = dir.cross(up).normalized();
    Vec3 forward = dir.cross(right).normalized();
    
    // Centre du quad : prolongé dans la direction de l'orientation
    Vec3 center = basePos + dir * (width * 0.5);
    
    // Générer quad subdivisé pour déformation physique future
    int subdivX = PLANAR_SUBDIVISIONS;
    int subdivY = PLANAR_SUBDIVISIONS;
    
    for (int iy = 0; iy <= subdivY; ++iy) {
        for (int ix = 0; ix <= subdivX; ++ix) {
            double u = static_cast<double>(ix) / subdivX - 0.5; // [-0.5, 0.5]
            double v = static_cast<double>(iy) / subdivY - 0.5; // [-0.5, 0.5]
            
            Vec3 localPos = right * (u * width) + forward * (v * height);
            Vec3 worldPos = center + localPos;
            
            vertices.push_back(worldPos);
            // Normale perpendiculaire au plan (right x forward)
            Vec3 normal = right.cross(forward).normalized();
            normals.push_back(normal);
            colors.push_back(attachment.appearance.color);
        }
    }
    
    // Générer indices pour quads
    for (int iy = 0; iy < subdivY; ++iy) {
        for (int ix = 0; ix < subdivX; ++ix) {
            int i0 = iy * (subdivX + 1) + ix;
            int i1 = i0 + 1;
            int i2 = (iy + 1) * (subdivX + 1) + ix + 1;
            int i3 = (iy + 1) * (subdivX + 1) + ix;
            
            // Triangle 1
            indices.push_back(i0);
            indices.push_back(i1);
            indices.push_back(i2);
            
            // Triangle 2
            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }
    
    mesh.addMesh(vertices, normals, colors, indices);
    return mesh;
}

Phenotype SimpleDeveloper::generateCylindricalAttachment(const Attachment& attachment,
                                                         const Vec3& basePos,
                                                         const Vec3& orientation) {
    Phenotype mesh;
    
    std::vector<Vec3> vertices;
    std::vector<Vec3> normals;
    std::vector<Color> colors;
    std::vector<uint32_t> indices;
    
    // Dimensions : size[0] = diamètre, size[1] = longueur
    double diameter = attachment.size[0];
    double length = attachment.size[1];
    double radius = diameter * 0.5;
    
    if (radius < 0.001 || length < 0.001) {
        return mesh; // Dimensions invalides
    }
    
    Vec3 direction = orientation.normalized();
    
    // Construire base orthonormale
    Vec3 up = {0, 1, 0};
    if (std::abs(direction.dot(up)) > 0.99) {
        up = {0, 0, 1};
    }
    Vec3 right = direction.cross(up).normalized();
    Vec3 forward = direction.cross(right).normalized();
    
    int radialSegments = 8;
    int lengthSegments = 2; // Nombre de segments le long de la longueur
    
    // Générer cylindre
    for (int l = 0; l <= lengthSegments; ++l) {
        double t = static_cast<double>(l) / lengthSegments;
        Vec3 center = basePos + direction * (length * t);
        
        for (int i = 0; i < radialSegments; ++i) {
            double angle = (2.0 * M_PI * i) / radialSegments;
            Vec3 radialDir = right * std::cos(angle) + forward * std::sin(angle);
            
            Vec3 vertex = center + radialDir * radius;
            vertices.push_back(vertex);
            normals.push_back(radialDir); // Normale radiale
            colors.push_back(attachment.appearance.color);
        }
    }
    
    // Indices pour le corps du cylindre
    for (int l = 0; l < lengthSegments; ++l) {
        for (int i = 0; i < radialSegments; ++i) {
            int next = (i + 1) % radialSegments;
            
            int i0 = l * radialSegments + i;
            int i1 = l * radialSegments + next;
            int i2 = (l + 1) * radialSegments + next;
            int i3 = (l + 1) * radialSegments + i;
            
            // Triangle 1
            indices.push_back(i0);
            indices.push_back(i1);
            indices.push_back(i2);
            
            // Triangle 2
            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }
    
    // Ajouter caps (bouts fermés)
    // Cap début
    Vec3 capCenter0 = basePos;
    uint32_t capCenterIdx0 = vertices.size();
    vertices.push_back(capCenter0);
    normals.push_back(-direction); // Normale vers l'arrière
    colors.push_back(attachment.appearance.color);
    
    for (int i = 0; i < radialSegments; ++i) {
        int next = (i + 1) % radialSegments;
        indices.push_back(capCenterIdx0);
        indices.push_back(next); // Inverser pour normale correcte
        indices.push_back(i);
    }
    
    // Cap fin
    Vec3 capCenter1 = basePos + direction * length;
    uint32_t capCenterIdx1 = vertices.size();
    vertices.push_back(capCenter1);
    normals.push_back(direction); // Normale vers l'avant
    colors.push_back(attachment.appearance.color);
    
    int lastRingStart = lengthSegments * radialSegments;
    for (int i = 0; i < radialSegments; ++i) {
        int next = (i + 1) % radialSegments;
        indices.push_back(capCenterIdx1);
        indices.push_back(lastRingStart + i);
        indices.push_back(lastRingStart + next);
    }
    
    mesh.addMesh(vertices, normals, colors, indices);
    return mesh;
}

bool SimpleDeveloper::findNodeInSpine(const Spine& spine, int nodeIndex, 
                                      Vec3& outPos, double& outRadius) const {
    if (nodeIndex < 0 || nodeIndex >= static_cast<int>(spine.nodes.size())) {
        return false;
    }
    
    outPos = spine.nodes[nodeIndex].pos;
    outRadius = spine.nodes[nodeIndex].radius;
    return true;
}

// ========== Phase 4.4 : Organizer Influence ==========

void SimpleDeveloper::applyOrganizerInfluence(Phenotype& phenotype, const Genome& genome) {
    if (genome.organizers.empty()) {
        return; // Pas d'organizers, pas d'influence
    }
    
    // Pour chaque vertex, calculer influence cumulative de tous les organizers
    std::vector<Vec3>& vertices = phenotype.vertices();
    
    for (size_t i = 0; i < vertices.size(); ++i) {
        Vec3& vertex = vertices[i];
        double totalInfluence = 0.0;
        Vec3 influenceVector = {0.0, 0.0, 0.0};
        
        // Accumuler influences de tous les organizers
        for (const auto& organizer : genome.organizers) {
            double influence = calculateOrganizerInfluence(vertex, organizer);
            
            if (influence > 0.0) {
                // Direction de l'influence : du vertex vers l'organizer
                Vec3 toOrganizer = {
                    organizer.position.x - vertex.x,
                    organizer.position.y - vertex.y,
                    organizer.position.z - vertex.z
                };
                
                // Normaliser la direction
                double length = std::sqrt(toOrganizer.x * toOrganizer.x + 
                                         toOrganizer.y * toOrganizer.y + 
                                         toOrganizer.z * toOrganizer.z);
                
                if (length > 1e-6) {
                    toOrganizer.x /= length;
                    toOrganizer.y /= length;
                    toOrganizer.z /= length;
                    
                    // L'influence déplace le vertex vers l'organizer, proportionnellement à intensity
                    double displacement = influence * organizer.intensity * organizer.radius * 0.1;
                    influenceVector.x += toOrganizer.x * displacement;
                    influenceVector.y += toOrganizer.y * displacement;
                    influenceVector.z += toOrganizer.z * displacement;
                    
                    totalInfluence += influence * organizer.intensity;
                }
            }
        }
        
        // Clamp l'influence totale pour éviter déformations extrêmes
        if (totalInfluence > MAX_ORGANIZER_INFLUENCE) {
            double scale = MAX_ORGANIZER_INFLUENCE / totalInfluence;
            influenceVector.x *= scale;
            influenceVector.y *= scale;
            influenceVector.z *= scale;
        }
        
        // Appliquer le déplacement au vertex
        vertex.x += influenceVector.x;
        vertex.y += influenceVector.y;
        vertex.z += influenceVector.z;
    }
    
    // Recalculer les normales après déformation (optionnel, pour meilleur rendu)
    if (!phenotype.vertices().empty() && !phenotype.indices().empty()) {
        std::vector<Vec3> newNormals = calculateSmoothNormals(phenotype.vertices(), 
                                                               phenotype.indices());
        phenotype.normals() = newNormals;
    }
}

double SimpleDeveloper::calculateOrganizerInfluence(const Vec3& point, 
                                                     const Organizer& organizer) const {
    // Calculer distance au point
    double dx = point.x - organizer.position.x;
    double dy = point.y - organizer.position.y;
    double dz = point.z - organizer.position.z;
    double distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    
    // Distance normalisée par le radius de l'organizer
    double normalizedDistance = distance / organizer.radius;
    
    // Appliquer la fonction de falloff
    double falloff = calculateFalloff(normalizedDistance, organizer.falloff);
    
    // L'influence est le produit du falloff et de la persistence
    return falloff * organizer.persistence;
}

double SimpleDeveloper::calculateFalloff(double distance, double falloff) const {
    if (distance <= 0.0) {
        return 1.0; // Influence maximale au centre
    }
    
    if (distance >= 1.0) {
        // Au-delà du radius, influence décroît exponentiellement
        // falloff contrôle la vitesse de décroissance
        return std::exp(-falloff * (distance - 1.0));
    }
    
    // À l'intérieur du radius, interpolation lisse
    // Utiliser une courbe en S (smoothstep) pour transition douce
    double t = 1.0 - distance; // Inverse pour que t=1 au centre
    double smooth = t * t * (3.0 - 2.0 * t); // Smoothstep
    
    // Mélanger avec une décroissance linéaire basée sur falloff
    double linear = 1.0 - distance;
    return smooth * (1.0 - falloff) + linear * falloff;
}

// ========== Phase 4.5 : Physical Constraints ==========

void SimpleDeveloper::applyPhysicalConstraints(Phenotype& phenotype, const Genome& genome) {
    if (phenotype.vertexCount() == 0) {
        return; // Pas de géométrie à contraindre
    }
    
    // Collecter les contraintes physiques moyennes de tous les spines et attachments
    double avgRigidity = 0.0;
    double avgMaxBendAngle = 180.0;
    int constraintCount = 0;
    
    // Analyser contraintes des spines
    for (const auto& spine : genome.spines) {
        // Valider les contraintes
        std::string warning = validateConstraints(spine.physicalConstraints);
        if (!warning.empty()) {
            // Dans une vraie application, on loggerait ici
            // std::cerr << "Warning: " << warning << std::endl;
        }
        
        avgRigidity += spine.physicalConstraints.rigidity;
        avgMaxBendAngle = std::min(avgMaxBendAngle, spine.physicalConstraints.maxBendAngle);
        constraintCount++;
    }
    
    // Analyser contraintes des attachments
    for (const auto& attachment : genome.attachments) {
        std::string warning = validateConstraints(attachment.physicalConstraints);
        if (!warning.empty()) {
            // Log warning
        }
        
        avgRigidity += attachment.physicalConstraints.rigidity;
        avgMaxBendAngle = std::min(avgMaxBendAngle, attachment.physicalConstraints.maxBendAngle);
        constraintCount++;
    }
    
    if (constraintCount > 0) {
        avgRigidity /= constraintCount;
    }
    
    // 1. Corriger les angles de pliage excessifs
    std::vector<Vec3>& vertices = phenotype.vertices();
    int corrections = correctBendAngles(vertices, avgMaxBendAngle);
    
    // 2. Appliquer scaling basé sur rigidity (épaisseur visuelle)
    applyRigidityScaling(phenotype, avgRigidity);
    
    // 3. Recalculer normales si corrections appliquées
    if (corrections > 0 && !phenotype.indices().empty()) {
        std::vector<Vec3> newNormals = calculateSmoothNormals(phenotype.vertices(), 
                                                               phenotype.indices());
        phenotype.normals() = newNormals;
    }
}

double SimpleDeveloper::calculateBendAngle(const Vec3& p0, const Vec3& p1, const Vec3& p2) const {
    // Vecteurs entre les points
    Vec3 v1 = {p1.x - p0.x, p1.y - p0.y, p1.z - p0.z};
    Vec3 v2 = {p2.x - p1.x, p2.y - p1.y, p2.z - p1.z};
    
    // Longueurs
    double len1 = std::sqrt(v1.x * v1.x + v1.y * v1.y + v1.z * v1.z);
    double len2 = std::sqrt(v2.x * v2.x + v2.y * v2.y + v2.z * v2.z);
    
    if (len1 < 1e-6 || len2 < 1e-6) {
        return 0.0; // Pas de courbure si segments trop courts
    }
    
    // Normaliser
    v1.x /= len1; v1.y /= len1; v1.z /= len1;
    v2.x /= len2; v2.y /= len2; v2.z /= len2;
    
    // Produit scalaire
    double dot = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
    
    // Clamper pour éviter erreurs numériques
    dot = std::max(-1.0, std::min(1.0, dot));
    
    // Angle en radians puis degrés
    double angleRad = std::acos(dot);
    double angleDeg = angleRad * 180.0 / M_PI;
    
    return angleDeg;
}

int SimpleDeveloper::correctBendAngles(std::vector<Vec3>& vertices, double maxBendAngle) {
    if (vertices.size() < 3 || maxBendAngle >= 180.0) {
        return 0; // Pas besoin de correction
    }
    
    int corrections = 0;
    
    // Parcourir par groupes de 3 vertices consécutifs
    // Note: Cette implémentation simple corrige localement
    // Une version plus sophistiquée utiliserait la topologie réelle
    for (size_t i = 0; i + 2 < vertices.size(); i += 3) {
        double angle = calculateBendAngle(vertices[i], vertices[i+1], vertices[i+2]);
        
        if (angle > maxBendAngle) {
            // Correction: déplacer le vertex central pour réduire l'angle
            // Interpolation linéaire entre les deux extrêmes
            double t = maxBendAngle / (angle + 1e-6); // Facteur de correction
            
            Vec3& p1 = vertices[i+1];
            const Vec3& p0 = vertices[i];
            const Vec3& p2 = vertices[i+2];
            
            // Calculer position idéale (moyenne pondérée)
            Vec3 ideal = {
                (p0.x + p2.x) * 0.5,
                (p0.y + p2.y) * 0.5,
                (p0.z + p2.z) * 0.5
            };
            
            // Lerp vers position idéale
            double alpha = 1.0 - t;
            p1.x = p1.x * (1.0 - alpha) + ideal.x * alpha;
            p1.y = p1.y * (1.0 - alpha) + ideal.y * alpha;
            p1.z = p1.z * (1.0 - alpha) + ideal.z * alpha;
            
            corrections++;
        }
    }
    
    return corrections;
}

void SimpleDeveloper::applyRigidityScaling(Phenotype& phenotype, double rigidity) {
    if (rigidity < 0.01 || phenotype.vertexCount() == 0) {
        return; // Pas de scaling nécessaire
    }
    
    // Calculer le centroïde de la géométrie
    Vec3 centroid = {0.0, 0.0, 0.0};
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        centroid.x += phenotype.vertices()[i].x;
        centroid.y += phenotype.vertices()[i].y;
        centroid.z += phenotype.vertices()[i].z;
    }
    centroid.x /= phenotype.vertexCount();
    centroid.y /= phenotype.vertexCount();
    centroid.z /= phenotype.vertexCount();
    
    // Facteur de scaling: rigidity élevée → épaississement
    double scaleFactor = 1.0 + rigidity * RIGIDITY_SCALE_FACTOR;
    
    // Appliquer scaling radial depuis le centroïde
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        Vec3& v = phenotype.vertices()[i];
        
        // Vecteur depuis centroïde
        Vec3 toVertex = {
            v.x - centroid.x,
            v.y - centroid.y,
            v.z - centroid.z
        };
        
        // Appliquer scaling
        v.x = centroid.x + toVertex.x * scaleFactor;
        v.y = centroid.y + toVertex.y * scaleFactor;
        v.z = centroid.z + toVertex.z * scaleFactor;
    }
}

std::string SimpleDeveloper::validateConstraints(const PhysicalConstraints& constraints) const {
    // Vérifier valeurs dans plages raisonnables
    if (constraints.rigidity < 0.0 || constraints.rigidity > 1.0) {
        return "Rigidity should be in [0,1], found: " + std::to_string(constraints.rigidity);
    }
    
    if (constraints.elasticity < 0.0 || constraints.elasticity > 1.0) {
        return "Elasticity should be in [0,1], found: " + std::to_string(constraints.elasticity);
    }
    
    // Vérifier combinaisons suspectes
    if (constraints.rigidity + constraints.elasticity > 1.5) {
        return "Warning: rigidity + elasticity > 1.5 may cause unrealistic behavior";
    }
    
    if (constraints.maxBendAngle < 0.0 || constraints.maxBendAngle > 180.0) {
        return "maxBendAngle should be in [0,180], found: " + std::to_string(constraints.maxBendAngle);
    }
    
    if (constraints.breakThreshold < 0.0 || constraints.breakThreshold > 1.0) {
        return "breakThreshold should be in [0,1], found: " + std::to_string(constraints.breakThreshold);
    }
    
    return ""; // Tout est valide
}

// ========== Phase 4.6 : Appearance Application ==========

void SimpleDeveloper::applyAppearance(Phenotype& phenotype, const Genome& genome) {
    if (phenotype.vertexCount() == 0) {
        return; // Pas de géométrie à colorer
    }
    
    // Collecter les apparences moyennes de tous les spines et attachments
    Color avgColor = {0.0, 0.0, 0.0}; // Commencer à zéro pour la moyenne
    double avgRoughness = 0.0;
    double avgMetallic = 0.0;
    double avgColorVariation = 0.0;
    int appearanceCount = 0;
    
    // Analyser apparences des spines
    for (const auto& spine : genome.spines) {
        avgColor.x += spine.appearance.color.x;
        avgColor.y += spine.appearance.color.y;
        avgColor.z += spine.appearance.color.z;
        avgRoughness += spine.appearance.roughness;
        avgMetallic += spine.appearance.metallic;
        avgColorVariation += spine.appearance.colorVariation;
        appearanceCount++;
    }
    
    // Analyser apparences des attachments
    for (const auto& attachment : genome.attachments) {
        avgColor.x += attachment.appearance.color.x;
        avgColor.y += attachment.appearance.color.y;
        avgColor.z += attachment.appearance.color.z;
        avgRoughness += attachment.appearance.roughness;
        avgMetallic += attachment.appearance.metallic;
        avgColorVariation += attachment.appearance.colorVariation;
        appearanceCount++;
    }
    
    if (appearanceCount > 0) {
        avgColor.x /= appearanceCount;
        avgColor.y /= appearanceCount;
        avgColor.z /= appearanceCount;
        avgRoughness /= appearanceCount;
        avgMetallic /= appearanceCount;
        avgColorVariation /= appearanceCount;
    } else {
        // Valeurs par défaut si aucune apparence définie
        avgColor = {0.5, 0.5, 0.5};
        avgRoughness = 0.5;
        avgMetallic = 0.0;
    }
    
    // Appliquer l'apparence à chaque vertex
    std::vector<Color>& colors = phenotype.colors();
    std::vector<double>& roughness = phenotype.roughness();
    std::vector<double>& metallic = phenotype.metallic();
    
    // Redimensionner les vecteurs de propriétés matériau si nécessaire
    roughness.resize(phenotype.vertexCount());
    metallic.resize(phenotype.vertexCount());
    
    // Si les couleurs n'ont pas été initialisées, les créer
    if (colors.size() != phenotype.vertexCount()) {
        colors.resize(phenotype.vertexCount());
    }
    
    // Appliquer couleur avec variation pour chaque vertex
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        // Générer seed unique basé sur position du vertex
        const Vec3& pos = phenotype.vertices()[i];
        uint32_t seed = static_cast<uint32_t>(
            (pos.x * 73856093) + (pos.y * 19349663) + (pos.z * 83492791)
        );
        
        // Appliquer variation de couleur
        colors[i] = applyColorVariation(avgColor, avgColorVariation, seed);
        
        // Appliquer propriétés matériau (avec légère variation aussi)
        double roughnessVar = (simpleRandom(seed + 1) - 0.5) * 0.1; // ±5%
        double metallicVar = (simpleRandom(seed + 2) - 0.5) * 0.1;
        
        roughness[i] = std::max(0.0, std::min(1.0, avgRoughness + roughnessVar));
        metallic[i] = std::max(0.0, std::min(1.0, avgMetallic + metallicVar));
    }
}

Color SimpleDeveloper::applyColorVariation(const Color& baseColor, double variation, uint32_t seed) const {
    if (variation < 0.01) {
        return baseColor; // Pas de variation
    }
    
    // Générer variations aléatoires pour chaque canal
    double varR = (simpleRandom(seed) - 0.5) * 2.0 * variation;
    double varG = (simpleRandom(seed + 1) - 0.5) * 2.0 * variation;
    double varB = (simpleRandom(seed + 2) - 0.5) * 2.0 * variation;
    
    // Appliquer variation et clamper dans [0,1]
    Color result;
    result.x = std::max(0.0, std::min(1.0, baseColor.x + varR));
    result.y = std::max(0.0, std::min(1.0, baseColor.y + varG));
    result.z = std::max(0.0, std::min(1.0, baseColor.z + varB));
    
    return result;
}

double SimpleDeveloper::simpleRandom(uint32_t seed) const {
    // Générateur pseudo-aléatoire simple (hash-based)
    // Utilise une fonction de hachage rapide
    seed = (seed ^ 61) ^ (seed >> 16);
    seed = seed + (seed << 3);
    seed = seed ^ (seed >> 4);
    seed = seed * 0x27d4eb2d;
    seed = seed ^ (seed >> 15);
    
    // Normaliser dans [0,1]
    return static_cast<double>(seed) / static_cast<double>(0xFFFFFFFF);
}

} // namespace PhenoLab
