/**
 * @file test_phenotype.cpp
 * @brief DEPRECATED (partiel) - Tests unitaires pour Phenotype (Phase 1.1)
 * 
 * Tests de base pour Phenotype conservés.
 * Tests dépendant de l'ancien système Genome/SimpleDeveloper désactivés.
 */

#include <gtest/gtest.h>
#include "core/Phenotype.h"
// #include "core/Genome.h"  // Ancien système supprimé
// #include "developer/SimpleDeveloper.h"  // Ancien système supprimé

using namespace PhenoLab;

// ========================================
// Tests Phenotype de base
// ========================================

TEST(PhenotypeTest, DefaultConstruction) {
    Phenotype p;
    
    EXPECT_EQ(p.vertexCount(), 0);
    EXPECT_EQ(p.triangleCount(), 0);
    EXPECT_EQ(p.indexCount(), 0);
}

TEST(PhenotypeTest, AddMeshSimple) {
    Phenotype p;
    
    // Créer un triangle simple
    std::vector<Vec3> vertices = {
        {0, 0, 0},
        {1, 0, 0},
        {0, 1, 0}
    };
    
    std::vector<Vec3> normals = {
        {0, 0, 1},
        {0, 0, 1},
        {0, 0, 1}
    };
    
    std::vector<Color> colors = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };
    
    std::vector<uint32_t> indices = {0, 1, 2};
    
    p.addMesh(vertices, normals, colors, indices);
    
    EXPECT_EQ(p.vertexCount(), 3);
    EXPECT_EQ(p.triangleCount(), 1);
    EXPECT_EQ(p.indexCount(), 3);
}

TEST(PhenotypeTest, AddMultipleMeshes) {
    Phenotype p;
    
    // Premier triangle
    std::vector<Vec3> vertices1 = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}};
    std::vector<Vec3> normals1 = {{0, 0, 1}, {0, 0, 1}, {0, 0, 1}};
    std::vector<Color> colors1 = {{1, 0, 0}, {1, 0, 0}, {1, 0, 0}};
    std::vector<uint32_t> indices1 = {0, 1, 2};
    
    p.addMesh(vertices1, normals1, colors1, indices1);
    
    EXPECT_EQ(p.vertexCount(), 3);
    EXPECT_EQ(p.triangleCount(), 1);
    
    // Deuxième triangle
    std::vector<Vec3> vertices2 = {{2, 0, 0}, {3, 0, 0}, {2, 1, 0}};
    std::vector<Vec3> normals2 = {{0, 0, 1}, {0, 0, 1}, {0, 0, 1}};
    std::vector<Color> colors2 = {{0, 1, 0}, {0, 1, 0}, {0, 1, 0}};
    std::vector<uint32_t> indices2 = {0, 1, 2}; // Indices relatifs
    
    p.addMesh(vertices2, normals2, colors2, indices2);
    
    EXPECT_EQ(p.vertexCount(), 6);
    EXPECT_EQ(p.triangleCount(), 2);
    EXPECT_EQ(p.indexCount(), 6);
    
    // Vérifier que les indices du second mesh sont décalés
    const auto& indices = p.indices();
    EXPECT_EQ(indices[3], 3); // Premier index du second mesh = 3 (offset)
    EXPECT_EQ(indices[4], 4);
    EXPECT_EQ(indices[5], 5);
}

TEST(PhenotypeTest, ClearPhenotype) {
    Phenotype p;
    
    std::vector<Vec3> vertices = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}};
    std::vector<Vec3> normals = {{0, 0, 1}, {0, 0, 1}, {0, 0, 1}};
    std::vector<Color> colors = {{1, 0, 0}, {1, 0, 0}, {1, 0, 0}};
    std::vector<uint32_t> indices = {0, 1, 2};
    
    p.addMesh(vertices, normals, colors, indices);
    EXPECT_GT(p.vertexCount(), 0);
    
    p.clear();
    
    EXPECT_EQ(p.vertexCount(), 0);
    EXPECT_EQ(p.triangleCount(), 0);
    EXPECT_EQ(p.indexCount(), 0);
}

TEST(PhenotypeTest, AccessorsReadOnly) {
    Phenotype p;
    
    std::vector<Vec3> vertices = {{0, 0, 0}};
    std::vector<Vec3> normals = {{0, 0, 1}};
    std::vector<Color> colors = {{1, 0, 0}};
    std::vector<uint32_t> indices = {0};
    
    p.addMesh(vertices, normals, colors, indices);
    
    const auto& v = p.vertices();
    EXPECT_EQ(v.size(), 1);
    EXPECT_DOUBLE_EQ(v[0].x, 0.0);
    
    const auto& n = p.normals();
    EXPECT_EQ(n.size(), 1);
    
    const auto& c = p.colors();
    EXPECT_EQ(c.size(), 1);
    
    const auto& i = p.indices();
    EXPECT_EQ(i.size(), 1);
}

// ========================================
// Tests SimpleDeveloper - DÉSACTIVÉS (ancien système)
// ========================================

#if 0  // Désactivé - ancien système SimpleDeveloper supprimé

TEST(SimpleDeveloperTest, DevelopMinimalGenome) {
    SimpleDeveloper dev;
    
    Genome g = createDefaultGenome();
    
    Phenotype p = dev.develop(g);
    
    // Le genome par défaut a au moins 1 spine avec nodes
    EXPECT_GT(p.vertexCount(), 0);
    EXPECT_GT(p.triangleCount(), 0);
}

TEST(SimpleDeveloperTest, DevelopSingleSpine) {
    SimpleDeveloper dev;
    
    Genome g;
    g.meta.id = "test_spine";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.1});
    g.spines.push_back(s);
    
    Phenotype p = dev.develop(g);
    
    // Un segment de spine devrait générer un cylindre
    EXPECT_GT(p.vertexCount(), 0);
    EXPECT_GT(p.triangleCount(), 0);
    
    // Vérifier que les vertices sont dans une plage raisonnable
    for (const auto& v : p.vertices()) {
        EXPECT_LT(v.x, 1.0);
        EXPECT_GT(v.x, -1.0);
        EXPECT_LT(v.y, 2.0);
        EXPECT_GT(v.y, -1.0);
    }
}

TEST(SimpleDeveloperTest, DevelopMultipleSpineSegments) {
    SimpleDeveloper dev;
    
    Genome g;
    g.meta.id = "test_multi";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 0.5, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1.0, 0}, 0.1});
    g.spines.push_back(s);
    
    Phenotype p = dev.develop(g);
    
    // 2 segments devraient générer plus de géométrie qu'un seul
    EXPECT_GT(p.vertexCount(), 10); // Au moins quelques vertices
    EXPECT_GT(p.triangleCount(), 5);
}

TEST(SimpleDeveloperTest, DevelopWithAttachment) {
    SimpleDeveloper dev;
    
    Genome g;
    g.meta.id = "test_attachment";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.1});
    g.spines.push_back(s);
    
    Attachment att;
    att.id = "att1";
    att.type = "planar";
    att.parentNode = 0;
    att.orientation = {1, 0, 0};
    att.size = {0.2, 0.2};
    g.attachments.push_back(att);
    
    Phenotype p = dev.develop(g);
    
    // Spine + attachment devrait générer plus de vertices
    EXPECT_GT(p.vertexCount(), 4); // Au moins les 4 coins du plan
    EXPECT_GT(p.triangleCount(), 2); // Au moins 2 triangles du plan
}

TEST(SimpleDeveloperTest, EmptyGenome) {
    SimpleDeveloper dev;
    
    Genome g;
    g.meta.id = "empty";
    
    Phenotype p = dev.develop(g);
    
    // Genome vide devrait donner phénotype vide
    EXPECT_EQ(p.vertexCount(), 0);
    EXPECT_EQ(p.triangleCount(), 0);
}

TEST(SimpleDeveloperTest, SpineWithOneNode) {
    SimpleDeveloper dev;
    
    Genome g;
    g.meta.id = "single_node";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1}); // Un seul node
    g.spines.push_back(s);
    
    Phenotype p = dev.develop(g);
    
    // Un seul node ne peut pas former de segment, donc pas de géométrie
    EXPECT_EQ(p.vertexCount(), 0);
}

TEST(SimpleDeveloperTest, ColorsAndNormalsPresent) {
    SimpleDeveloper dev;
    
    Genome g;
    g.meta.id = "test_attributes";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.1});
    g.spines.push_back(s);
    
    Phenotype p = dev.develop(g);
    
    // Vérifier que colors et normals ont la même taille que vertices
    EXPECT_EQ(p.colors().size(), p.vertices().size());
    EXPECT_EQ(p.normals().size(), p.vertices().size());
    
    // Vérifier que les normales ne sont pas nulles
    for (const auto& n : p.normals()) {
        double len = n.length();
        EXPECT_GT(len, 0.5); // Devrait être environ 1.0 (normalisé)
    }
}

TEST(SimpleDeveloperTest, AttachmentInvalidParentNode) {
    SimpleDeveloper dev;
    
    Genome g;
    g.meta.id = "invalid_parent";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.1});
    g.spines.push_back(s);
    
    Attachment att;
    att.id = "att1";
    att.parentNode = 10; // Index invalide
    att.orientation = {1, 0, 0};
    att.size = {0.2, 0.2};
    g.attachments.push_back(att);
    
    Phenotype p = dev.develop(g);
    
    // Ne devrait pas crasher, juste skip l'attachment invalide
    EXPECT_GT(p.vertexCount(), 0); // Spine toujours généré
}

// ========================================
// Tests structures auxiliaires
// ========================================

TEST(SpineSegmentTest, Construction) {
    SpineSegment seg;
    seg.startPos = {0, 0, 0};
    seg.endPos = {0, 1, 0};
    seg.startRadius = 0.1;
    seg.endRadius = 0.05;
    
    Vec3 diff = seg.endPos - seg.startPos;
    seg.length = diff.length();
    seg.direction = diff.normalized();
    
    EXPECT_DOUBLE_EQ(seg.length, 1.0);
    EXPECT_DOUBLE_EQ(seg.direction.y, 1.0);
}

TEST(AppendixMeshTest, Construction) {
    AppendixMesh mesh;
    mesh.attachmentPoint = {1, 2, 3};
    mesh.orientation = {1, 0, 0};
    
    mesh.vertices.push_back({0, 0, 0});
    mesh.normals.push_back({0, 1, 0});
    mesh.colors.push_back({1, 0, 0});
    mesh.indices.push_back(0);
    
    EXPECT_EQ(mesh.vertices.size(), 1);
    EXPECT_EQ(mesh.normals.size(), 1);
}

// ========== Phase 4.2 Tests: Advanced Spine Geometry ==========

TEST(AdvancedSpineTest, LinearSpineGeneratesContinuousCylinder) {
    // Test: spine linéaire (3 nodes alignés) → cylindre continu
    Genome genome;
    Spine spine;
    spine.id = "test_spine";
    
    // 3 nodes alignés verticalement
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.1});
    spine.nodes.push_back({{0, 2, 0}, 0.1});
    
    spine.growthRules.curvatureSensitivity = 0.0; // Pas de courbure
    spine.appearance.color = {0.5, 0.5, 0.5};
    
    genome.spines.push_back(spine);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Vérifier qu'un mesh est généré
    EXPECT_GT(phenotype.vertexCount(), 0);
    EXPECT_GT(phenotype.triangleCount(), 0);
    
    // Vérifier que les vertices sont bien répartis le long de l'axe Y
    const auto& vertices = phenotype.vertices();
    bool hasLowY = false, hasMidY = false, hasHighY = false;
    for (const auto& v : vertices) {
        if (v.y < 0.5) hasLowY = true;
        if (v.y > 0.5 && v.y < 1.5) hasMidY = true;
        if (v.y > 1.5) hasHighY = true;
    }
    EXPECT_TRUE(hasLowY && hasMidY && hasHighY);
}

TEST(AdvancedSpineTest, CurvedSpineGeneratesBentMesh) {
    // Test: spine courbé (nodes non-alignés) → mesh courbé
    Genome genome;
    Spine spine;
    spine.id = "curved_spine";
    
    // Nodes formant une courbe
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0.5, 1, 0}, 0.1});
    spine.nodes.push_back({{1.0, 2, 0}, 0.1});
    spine.nodes.push_back({{1.5, 3, 0}, 0.1});
    
    spine.growthRules.curvatureSensitivity = 1.0; // Courbure activée
    spine.appearance.color = {0.5, 0.5, 0.5};
    
    genome.spines.push_back(spine);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Vérifier qu'un mesh courbé est généré (plus de vertices que linéaire)
    EXPECT_GT(phenotype.vertexCount(), 16); // Au moins quelques subdivisions
    EXPECT_GT(phenotype.triangleCount(), 0);
    
    // Vérifier que les vertices s'étendent en X (courbure)
    const auto& vertices = phenotype.vertices();
    double minX = 1e9, maxX = -1e9;
    for (const auto& v : vertices) {
        minX = std::min(minX, v.x);
        maxX = std::max(maxX, v.x);
    }
    EXPECT_GT(maxX - minX, 0.5); // Largeur significative en X
}

TEST(AdvancedSpineTest, BranchingCreatesCorrectAngle) {
    // Test: branching avec prob=1.0, angle spécifié → branch créé à angle correct
    Genome genome;
    Spine spine;
    spine.id = "branching_spine";
    
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.1});
    spine.nodes.push_back({{0, 2, 0}, 0.1});
    
    spine.growthRules.curvatureSensitivity = 0.5;
    spine.growthRules.branchingProbability = 1.0; // Toujours brancher
    spine.growthRules.branchingAngleRange = {45.0, 45.0}; // Angle fixe de 45°
    spine.growthRules.radialRepetition = false;
    spine.appearance.color = {0.5, 0.5, 0.5};
    
    genome.spines.push_back(spine);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Avec branching, on doit avoir significativement plus de geometry
    EXPECT_GT(phenotype.vertexCount(), 50); // Spine + branches
    EXPECT_GT(phenotype.triangleCount(), 10);
    
    // Vérifier que les vertices s'étendent radialement (branches)
    const auto& vertices = phenotype.vertices();
    double maxRadius = 0.0;
    for (const auto& v : vertices) {
        double r = std::sqrt(v.x * v.x + v.z * v.z);
        maxRadius = std::max(maxRadius, r);
    }
    EXPECT_GT(maxRadius, 0.15); // Les branches s'étendent radialement
}

TEST(AdvancedSpineTest, RadialRepetitionCreatesMultipleBranches) {
    // Test: radialRepetition + N=4 → 4 branches équiréparties
    // Initialiser rand pour test déterministe
    srand(42);
    
    Genome genome;
    Spine spine;
    spine.id = "radial_spine";
    
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.1});
    spine.nodes.push_back({{0, 2, 0}, 0.1}); // 3 nodes pour plus de chances de branching
    
    spine.growthRules.curvatureSensitivity = 0.0;
    spine.growthRules.branchingProbability = 1.0; // Toujours brancher
    spine.growthRules.branchingAngleRange = {30.0, 30.0};
    spine.growthRules.radialRepetition = true; // 4 branches équiréparties
    spine.appearance.color = {0.5, 0.5, 0.5};
    
    genome.spines.push_back(spine);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Avec branches radiales, plus de géométrie que sans branches
    // Attentes réalistes: au moins le spine de base + quelques branches
    EXPECT_GT(phenotype.vertexCount(), 16); // Plus que le spine seul
    EXPECT_GT(phenotype.triangleCount(), 8);
    
    // Vérifier répartition symétrique des vertices
    const auto& vertices = phenotype.vertices();
    
    // Compter vertices dans chaque quadrant (±X, ±Z)
    int quadrants[4] = {0, 0, 0, 0};
    for (const auto& v : vertices) {
        if (v.y > 0.2) { // Ignorer le spine principal (près de y=0)
            if (v.x > 0.05 && v.z > 0.05) quadrants[0]++;
            else if (v.x < -0.05 && v.z > 0.05) quadrants[1]++;
            else if (v.x < -0.05 && v.z < -0.05) quadrants[2]++;
            else if (v.x > 0.05 && v.z < -0.05) quadrants[3]++;
        }
    }
    
    // Au moins 2 quadrants doivent avoir des vertices (répartition radiale)
    int filledQuadrants = 0;
    for (int count : quadrants) {
        if (count > 0) filledQuadrants++;
    }
    EXPECT_GE(filledQuadrants, 2);
}

TEST(BranchSegmentTest, ConstructionPhase42) {
    BranchSegment branch;
    branch.parentNodeIndex = 1;
    branch.depth = 0;
    branch.branchDirection = {1, 0, 0};
    branch.angle = 45.0;
    
    branch.nodes.push_back({{1, 0, 0}, 0.05});
    branch.nodes.push_back({{2, 0, 0}, 0.03});
    
    EXPECT_EQ(branch.parentNodeIndex, 1);
    EXPECT_EQ(branch.depth, 0);
    EXPECT_EQ(branch.nodes.size(), 2);
    EXPECT_DOUBLE_EQ(branch.angle, 45.0);
}

// ========== Phase 4.3 Tests: Advanced Attachment Geometry ==========

TEST(AdvancedAttachmentTest, PlanarAttachmentCorrectDimensions) {
    // Test: attachment planar → quad avec bonnes dimensions
    Genome genome;
    
    // Créer un spine simple
    Spine spine;
    spine.id = "spine1";
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.1});
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Créer un attachment planar
    Attachment attachment;
    attachment.id = "fin1";
    attachment.type = "planar";
    attachment.parentNode = 0; // Attaché au premier node
    attachment.orientation = {1, 0, 0}; // Direction X+
    attachment.size = {0.5, 0.3}; // Largeur 0.5, hauteur 0.3
    attachment.appearance.color = {1, 0, 0};
    genome.attachments.push_back(attachment);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Vérifier qu'un mesh est généré
    EXPECT_GT(phenotype.vertexCount(), 0);
    
    // Vérifier que des vertices s'étendent en X (direction de l'attachment)
    const auto& vertices = phenotype.vertices();
    double maxX = -1e9;
    int verticesInXDirection = 0;
    
    for (const auto& v : vertices) {
        maxX = std::max(maxX, v.x);
        if (v.x > 0.15) { // Au-delà du radius du spine parent (0.1)
            verticesInXDirection++;
        }
    }
    
    // Vérifier qu'il y a des vertices qui s'étendent dans la direction X
    EXPECT_GT(verticesInXDirection, 0);
    
    // L'attachment devrait s'étendre jusqu'à environ parentRadius + size[0]/2
    // = 0.1 + 0.25 = 0.35 minimum
    EXPECT_GT(maxX, 0.2);
}

TEST(AdvancedAttachmentTest, CylindricalAttachmentCorrectOrientation) {
    // Test: attachment cylindrical → cylindre bien orienté
    Genome genome;
    
    // Créer un spine simple
    Spine spine;
    spine.id = "spine1";
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.1});
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Créer un attachment cylindrical
    Attachment attachment;
    attachment.id = "tentacle1";
    attachment.type = "cylindrical";
    attachment.parentNode = 0;
    attachment.orientation = {1, 0, 0}; // Direction X+
    attachment.size = {0.1, 0.5}; // Diamètre 0.1, longueur 0.5
    attachment.appearance.color = {0, 1, 0};
    genome.attachments.push_back(attachment);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Vérifier qu'un mesh cylindrique est généré
    EXPECT_GT(phenotype.vertexCount(), 20); // Cylindre a beaucoup plus de vertices qu'un quad
    
    // Vérifier que le cylindre s'étend en X (direction de l'orientation)
    const auto& vertices = phenotype.vertices();
    double maxX = -1e9;
    for (const auto& v : vertices) {
        maxX = std::max(maxX, v.x);
    }
    
    // Le cylindre devrait s'étendre jusqu'à environ 0.5 en X (longueur + offset du spine)
    EXPECT_GT(maxX, 0.3);
}

TEST(AdvancedAttachmentTest, ParentNodePositioning) {
    // Test: parentNode=1 → position cohérente avec spine node 1
    Genome genome;
    
    // Créer un spine
    Spine spine;
    spine.id = "spine1";
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.15}); // Node 1 à y=1 avec radius 0.15
    spine.nodes.push_back({{0, 2, 0}, 0.1});
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Attachment au node 1
    Attachment attachment;
    attachment.id = "fin1";
    attachment.type = "planar";
    attachment.parentNode = 1; // Node du milieu
    attachment.orientation = {1, 0, 0};
    attachment.size = {0.2, 0.2};
    attachment.appearance.color = {1, 0, 0};
    genome.attachments.push_back(attachment);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Vérifier que des vertices existent près de y=1 (position du node 1)
    const auto& vertices = phenotype.vertices();
    bool hasVerticesNearY1 = false;
    for (const auto& v : vertices) {
        if (std::abs(v.y - 1.0) < 0.3) { // Tolérance pour attachment
            hasVerticesNearY1 = true;
            break;
        }
    }
    
    EXPECT_TRUE(hasVerticesNearY1);
}

TEST(AdvancedAttachmentTest, OrientationDirection) {
    // Test: orientation=[1,0,0] → appendice pointe vers X+
    Genome genome;
    
    // Créer un spine vertical
    Spine spine;
    spine.id = "spine1";
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.1});
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Attachment pointant vers X+
    Attachment attachment1;
    attachment1.id = "fin_x";
    attachment1.type = "planar";
    attachment1.parentNode = 0;
    attachment1.orientation = {1, 0, 0}; // X+
    attachment1.size = {0.3, 0.3};
    attachment1.appearance.color = {1, 0, 0};
    genome.attachments.push_back(attachment1);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Vérifier que des vertices s'étendent vers X+
    const auto& vertices = phenotype.vertices();
    int positiveXVertices = 0;
    double maxX = -1e9;
    
    for (const auto& v : vertices) {
        maxX = std::max(maxX, v.x);
        if (v.x > 0.15) { // Au-delà du spine (radius ~0.1 + offset)
            positiveXVertices++;
        }
    }
    
    // Vérifier qu'il y a plusieurs vertices dans la direction X+
    EXPECT_GT(positiveXVertices, 0);
    EXPECT_GT(maxX, 0.15);
}

TEST(AdvancedAttachmentTest, InvalidParentNodeHandled) {
    // Test: parentNode invalide → skip gracefully sans crash
    Genome genome;
    
    Spine spine;
    spine.id = "spine1";
    spine.nodes.push_back({{0, 0, 0}, 0.1});
    spine.nodes.push_back({{0, 1, 0}, 0.1}); // Besoin de 2 nodes minimum
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Attachment avec parentNode invalide
    Attachment attachment;
    attachment.id = "bad_fin";
    attachment.type = "planar";
    attachment.parentNode = 10; // Invalide (spine n'a qu'un node)
    attachment.orientation = {1, 0, 0};
    attachment.size = {0.2, 0.2};
    attachment.appearance.color = {1, 0, 0};
    genome.attachments.push_back(attachment);
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Devrait générer seulement le spine, pas l'attachment
    // Pas de crash attendu
    EXPECT_GT(phenotype.vertexCount(), 0); // Au moins le spine
}

// ========================================
// Phase 4.4 : Organizer Influence Tests
// ========================================

/**
 * @brief Test que les organizers proches influencent les vertices
 * 
 * Vérifie qu'un organizer proche déplace les vertices vers lui
 */
TEST(OrganizerInfluenceTest, CloseOrganizerInfluencesVertices) {
    // Créer genome avec spine simple et organizer proche
    Genome genome;
    genome.meta.id = "test-organizer-close";
    
    // Spine vertical simple
    Spine spine;
    spine.id = "spine-main";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spine.growthRules.curvatureSensitivity = 0.0; // Pas de courbure
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Organizer proche du spine (à droite)
    Organizer organizer;
    organizer.id = "org-right";
    organizer.position = {0.3, 0.5, 0.0}; // À côté du milieu du spine
    organizer.radius = 0.5;
    organizer.intensity = 1.0;
    organizer.falloff = 0.5;
    organizer.persistence = 1.0;
    genome.organizers.push_back(organizer);
    
    // Générer phénotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // Vérifier que des vertices ont été générés
    ASSERT_GT(phenotype.vertexCount(), 0);
    
    // Calculer le centroïde avant influence (théoriquement devrait être proche de x=0)
    // Après influence, devrait être décalé vers l'organizer (x > 0)
    double avgX = 0.0;
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        avgX += phenotype.vertices()[i].x;
    }
    avgX /= phenotype.vertexCount();
    
    // Le centroïde devrait être déplacé vers l'organizer (x positif)
    EXPECT_GT(avgX, 0.0) << "Vertices should be displaced toward organizer";
}

/**
 * @brief Test que les organizers éloignés n'influencent pas les vertices
 * 
 * Vérifie qu'un organizer très éloigné n'a pas d'effet sur la géométrie
 */
TEST(OrganizerInfluenceTest, DistantOrganizerNoInfluence) {
    // Créer genome avec spine et organizer très éloigné
    Genome genome;
    genome.meta.id = "test-organizer-distant";
    
    // Spine vertical simple
    Spine spine;
    spine.id = "spine-main";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spine.growthRules.curvatureSensitivity = 0.0;
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Organizer très éloigné
    Organizer farOrganizer;
    farOrganizer.id = "org-far";
    farOrganizer.position = {100.0, 100.0, 100.0}; // Très loin
    farOrganizer.radius = 0.5;
    farOrganizer.intensity = 1.0;
    farOrganizer.falloff = 0.5;
    farOrganizer.persistence = 1.0;
    genome.organizers.push_back(farOrganizer);
    
    // Générer phénotype avec organizer
    SimpleDeveloper developer;
    Phenotype phenotypeWithOrganizer = developer.develop(genome);
    
    // Générer phénotype sans organizer pour comparaison
    genome.organizers.clear();
    Phenotype phenotypeWithoutOrganizer = developer.develop(genome);
    
    // Les deux devraient avoir le même nombre de vertices
    EXPECT_EQ(phenotypeWithOrganizer.vertexCount(), phenotypeWithoutOrganizer.vertexCount());
    
    // Calculer la différence de position moyenne
    double maxDiff = 0.0;
    for (size_t i = 0; i < phenotypeWithOrganizer.vertexCount(); ++i) {
        const Vec3& v1 = phenotypeWithOrganizer.vertices()[i];
        const Vec3& v2 = phenotypeWithoutOrganizer.vertices()[i];
        double diff = std::sqrt((v1.x - v2.x) * (v1.x - v2.x) +
                               (v1.y - v2.y) * (v1.y - v2.y) +
                               (v1.z - v2.z) * (v1.z - v2.z));
        maxDiff = std::max(maxDiff, diff);
    }
    
    // La différence devrait être négligeable (< 1e-3)
    EXPECT_LT(maxDiff, 1e-3) << "Distant organizer should have negligible influence";
}

/**
 * @brief Test que plusieurs organizers combinent leurs influences
 * 
 * Vérifie que les influences de multiples organizers s'accumulent correctement
 */
TEST(OrganizerInfluenceTest, MultipleOrganizersAccumulate) {
    // Créer genome avec spine et deux organizers opposés
    Genome genome;
    genome.meta.id = "test-multi-organizers";
    
    // Spine vertical simple au centre
    Spine spine;
    spine.id = "spine-main";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spine.growthRules.curvatureSensitivity = 0.0;
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Organizer à gauche
    Organizer orgLeft;
    orgLeft.id = "org-left";
    orgLeft.position = {-0.3, 0.5, 0.0};
    orgLeft.radius = 0.4;
    orgLeft.intensity = 0.8;
    orgLeft.falloff = 0.5;
    orgLeft.persistence = 1.0;
    genome.organizers.push_back(orgLeft);
    
    // Organizer à droite (plus intense)
    Organizer orgRight;
    orgRight.id = "org-right";
    orgRight.position = {0.3, 0.5, 0.0};
    orgRight.radius = 0.4;
    orgRight.intensity = 1.2; // Plus intense
    orgRight.falloff = 0.5;
    orgRight.persistence = 1.0;
    genome.organizers.push_back(orgRight);
    
    // Générer phénotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    ASSERT_GT(phenotype.vertexCount(), 0);
    
    // Calculer position moyenne en X
    double avgX = 0.0;
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        avgX += phenotype.vertices()[i].x;
    }
    avgX /= phenotype.vertexCount();
    
    // L'organizer de droite étant plus intense, le centroïde devrait être déplacé vers la droite
    EXPECT_GT(avgX, 0.0) << "Stronger right organizer should pull vertices right";
    
    // Vérifier que l'influence n'est pas excessive (< 1.0 unité de déplacement moyen)
    EXPECT_LT(std::abs(avgX), 1.0) << "Combined influence should be reasonable";
}

/**
 * @brief Test que l'influence totale est clampée pour éviter déformations extrêmes
 * 
 * Vérifie que MAX_ORGANIZER_INFLUENCE limite les déplacements excessifs
 */
TEST(OrganizerInfluenceTest, InfluenceIsClamped) {
    // Créer genome avec spine et organizer très intense
    Genome genome;
    genome.meta.id = "test-clamp";
    
    // Spine vertical simple
    Spine spine;
    spine.id = "spine-main";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spine.growthRules.curvatureSensitivity = 0.0;
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Plusieurs organizers très intenses au même endroit (pour forcer clamping)
    for (int i = 0; i < 5; ++i) {
        Organizer org;
        org.id = "org-intense-" + std::to_string(i);
        org.position = {0.2, 0.5, 0.0};
        org.radius = 0.8;
        org.intensity = 2.0; // Très intense
        org.falloff = 0.1; // Falloff faible = influence forte
        org.persistence = 1.0;
        genome.organizers.push_back(org);
    }
    
    // Générer phénotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    ASSERT_GT(phenotype.vertexCount(), 0);
    
    // Calculer déplacement maximal depuis l'origine théorique
    double maxDisplacement = 0.0;
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        const Vec3& v = phenotype.vertices()[i];
        // Position initiale théorique serait sur cylindre de radius ~0.1 autour de y-axis
        double displacement = std::sqrt(v.x * v.x + v.z * v.z) - 0.1;
        maxDisplacement = std::max(maxDisplacement, displacement);
    }
    
    // Le déplacement maximal devrait être limité par le clamping
    // Avec MAX_ORGANIZER_INFLUENCE=2.0 et radius~0.1, displacement < 0.5 raisonnable
    EXPECT_LT(maxDisplacement, 1.0) << "Influence should be clamped to prevent extreme deformation";
}

// ========================================
// Phase 4.5 : Physical Constraints Tests
// ========================================

/**
 * @brief Test que maxBendAngle corrige les angles excessifs
 * 
 * Vérifie qu'un spine fortement courbé est corrigé pour respecter maxBendAngle
 */
TEST(PhysicalConstraintsTest, BendAngleCorrected) {
    // Créer genome avec spine fortement courbé
    Genome genome;
    genome.meta.id = "test-bend-correction";
    
    // Spine en forme de V très aigu (angle ~60°)
    Spine spine;
    spine.id = "spine-bent";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1},
        {{0.5, 1.5, 0}, 0.1}  // Point qui crée angle aigu
    };
    spine.growthRules.curvatureSensitivity = 0.0; // Pas de courbure automatique
    spine.physicalConstraints.maxBendAngle = 120.0; // Limite stricte
    spine.physicalConstraints.rigidity = 0.3;
    spine.appearance.color = {0.5, 0.5, 0.5};
    genome.spines.push_back(spine);
    
    // Générer phénotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    ASSERT_GT(phenotype.vertexCount(), 0);
    
    // Analyser les angles dans le mesh généré
    // Avec maxBendAngle=120°, les angles devraient être plus doux
    // Vérifier que le point final n'est pas aussi loin latéralement
    double maxX = 0.0;
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        maxX = std::max(maxX, phenotype.vertices()[i].x);
    }
    
    // Avec correction, maxX devrait être < 0.5 (la valeur originale du node)
    // Car le vertex central est déplacé vers une position plus droite
    EXPECT_LT(maxX, 0.6) << "Bend angle correction should limit lateral displacement";
}

/**
 * @brief Test que rigidity élevée augmente l'épaisseur visuelle
 * 
 * Vérifie qu'un spine avec rigidity élevée génère une géométrie plus épaisse
 */
TEST(PhysicalConstraintsTest, RigidityIncreasesThickness) {
    // Créer deux genomes identiques sauf rigidity
    Genome genomeLowRigidity;
    genomeLowRigidity.meta.id = "test-low-rigidity";
    
    Spine spineLow;
    spineLow.id = "spine-main";
    spineLow.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spineLow.growthRules.curvatureSensitivity = 0.0;
    spineLow.physicalConstraints.rigidity = 0.1; // Faible rigidité
    spineLow.appearance.color = {0.5, 0.5, 0.5};
    genomeLowRigidity.spines.push_back(spineLow);
    
    Genome genomeHighRigidity = genomeLowRigidity;
    genomeHighRigidity.meta.id = "test-high-rigidity";
    genomeHighRigidity.spines[0].physicalConstraints.rigidity = 0.9; // Haute rigidité
    
    // Générer phénotypes
    SimpleDeveloper developer;
    Phenotype phenotypeLow = developer.develop(genomeLowRigidity);
    Phenotype phenotypeHigh = developer.develop(genomeHighRigidity);
    
    ASSERT_GT(phenotypeLow.vertexCount(), 0);
    ASSERT_GT(phenotypeHigh.vertexCount(), 0);
    
    // Calculer rayon moyen (distance depuis l'axe Y)
    auto calculateAvgRadius = [](const Phenotype& p) {
        double sumRadius = 0.0;
        for (size_t i = 0; i < p.vertexCount(); ++i) {
            const Vec3& v = p.vertices()[i];
            double r = std::sqrt(v.x * v.x + v.z * v.z);
            sumRadius += r;
        }
        return sumRadius / p.vertexCount();
    };
    
    double avgRadiusLow = calculateAvgRadius(phenotypeLow);
    double avgRadiusHigh = calculateAvgRadius(phenotypeHigh);
    
    // Avec rigidity élevée, le rayon moyen devrait être plus grand (scaling appliqué)
    EXPECT_GT(avgRadiusHigh, avgRadiusLow) << "High rigidity should increase thickness";
    
    // Vérifier que la différence est significative (> 5%)
    double percentIncrease = (avgRadiusHigh - avgRadiusLow) / avgRadiusLow;
    EXPECT_GT(percentIncrease, 0.05) << "Rigidity scaling should be noticeable";
}

/**
 * @brief Test que validateConstraints détecte configurations invalides
 * 
 * Vérifie que des contraintes physiques invalides génèrent des warnings
 */
TEST(PhysicalConstraintsTest, InvalidConstraintsDetected) {
    SimpleDeveloper developer;
    
    // Test 1: rigidity hors limites
    {
        Genome genome;
        genome.meta.id = "test-invalid-rigidity";
        
        Spine spine;
        spine.id = "spine-invalid";
        spine.nodes = {{{0, 0, 0}, 0.1}, {{0, 1, 0}, 0.1}};
        spine.physicalConstraints.rigidity = 1.5; // Invalide > 1.0
        spine.appearance.color = {0.5, 0.5, 0.5};
        genome.spines.push_back(spine);
        
        // Développer devrait fonctionner malgré le warning
        Phenotype phenotype = developer.develop(genome);
        EXPECT_GT(phenotype.vertexCount(), 0) << "Should generate geometry despite invalid rigidity";
    }
    
    // Test 2: rigidity + elasticity > 1.5
    {
        Genome genome;
        genome.meta.id = "test-high-combined";
        
        Spine spine;
        spine.id = "spine-combined";
        spine.nodes = {{{0, 0, 0}, 0.1}, {{0, 1, 0}, 0.1}};
        spine.physicalConstraints.rigidity = 0.9;
        spine.physicalConstraints.elasticity = 0.8; // Total = 1.7 > 1.5
        spine.appearance.color = {0.5, 0.5, 0.5};
        genome.spines.push_back(spine);
        
        Phenotype phenotype = developer.develop(genome);
        EXPECT_GT(phenotype.vertexCount(), 0) << "Should generate geometry with warning about combined constraints";
    }
    
    // Test 3: maxBendAngle hors limites
    {
        Genome genome;
        genome.meta.id = "test-invalid-angle";
        
        Spine spine;
        spine.id = "spine-angle";
        spine.nodes = {{{0, 0, 0}, 0.1}, {{0, 1, 0}, 0.1}};
        spine.physicalConstraints.maxBendAngle = 200.0; // Invalide > 180
        spine.appearance.color = {0.5, 0.5, 0.5};
        genome.spines.push_back(spine);
        
        Phenotype phenotype = developer.develop(genome);
        EXPECT_GT(phenotype.vertexCount(), 0) << "Should generate geometry despite invalid maxBendAngle";
    }
}

// ========================================
// Phase 4.6 : Appearance Application Tests
// ========================================

/**
 * @brief Test que les couleurs sont correctement assignées aux vertices
 * 
 * Vérifie qu'un genome avec une couleur spécifique génère des vertices colorés
 */
TEST(AppearanceTest, ColorAssignedToVertices) {
    // Créer genome avec couleur rouge
    Genome genome;
    genome.meta.id = "test-color-red";
    
    Spine spine;
    spine.id = "spine-main";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spine.growthRules.curvatureSensitivity = 0.0;
    spine.appearance.color = {1.0, 0.0, 0.0}; // Rouge pur
    spine.appearance.colorVariation = 0.0; // Pas de variation
    genome.spines.push_back(spine);
    
    // Générer phénotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    ASSERT_GT(phenotype.vertexCount(), 0);
    ASSERT_EQ(phenotype.colors().size(), phenotype.vertexCount());
    
    // Vérifier que les couleurs sont proches du rouge
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        const Color& color = phenotype.colors()[i];
        EXPECT_NEAR(color.x, 1.0, 0.1) << "Red channel should be near 1.0";
        EXPECT_NEAR(color.y, 0.0, 0.1) << "Green channel should be near 0.0";
        EXPECT_NEAR(color.z, 0.0, 0.1) << "Blue channel should be near 0.0";
    }
}

/**
 * @brief Test que colorVariation crée des variations de couleur
 * 
 * Vérifie qu'avec colorVariation > 0, les couleurs varient autour de la couleur de base
 */
TEST(AppearanceTest, ColorVariationApplied) {
    // Créer deux genomes identiques sauf colorVariation
    Genome genomeNoVariation;
    genomeNoVariation.meta.id = "test-no-variation";
    
    Spine spineNoVar;
    spineNoVar.id = "spine-main";
    spineNoVar.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spineNoVar.growthRules.curvatureSensitivity = 0.0;
    spineNoVar.appearance.color = {0.5, 0.5, 0.5};
    spineNoVar.appearance.colorVariation = 0.0; // Pas de variation
    genomeNoVariation.spines.push_back(spineNoVar);
    
    Genome genomeWithVariation = genomeNoVariation;
    genomeWithVariation.meta.id = "test-with-variation";
    genomeWithVariation.spines[0].appearance.colorVariation = 0.3; // 30% variation
    
    // Générer phénotypes
    SimpleDeveloper developer;
    Phenotype phenotypeNoVar = developer.develop(genomeNoVariation);
    Phenotype phenotypeWithVar = developer.develop(genomeWithVariation);
    
    ASSERT_GT(phenotypeNoVar.vertexCount(), 0);
    ASSERT_GT(phenotypeWithVar.vertexCount(), 0);
    
    // Calculer variance des couleurs
    auto calculateColorVariance = [](const Phenotype& p) {
        double sumR = 0.0, sumG = 0.0, sumB = 0.0;
        for (const auto& c : p.colors()) {
            sumR += c.x;
            sumG += c.y;
            sumB += c.z;
        }
        double avgR = sumR / p.colors().size();
        double avgG = sumG / p.colors().size();
        double avgB = sumB / p.colors().size();
        
        double varR = 0.0, varG = 0.0, varB = 0.0;
        for (const auto& c : p.colors()) {
            varR += (c.x - avgR) * (c.x - avgR);
            varG += (c.y - avgG) * (c.y - avgG);
            varB += (c.z - avgB) * (c.z - avgB);
        }
        return (varR + varG + varB) / (3.0 * p.colors().size());
    };
    
    double varianceNoVar = calculateColorVariance(phenotypeNoVar);
    double varianceWithVar = calculateColorVariance(phenotypeWithVar);
    
    // Avec variation, la variance devrait être plus élevée
    EXPECT_GT(varianceWithVar, varianceNoVar) << "Color variation should increase variance";
}

/**
 * @brief Test que roughness et metallic sont stockés correctement
 * 
 * Vérifie que les propriétés matériau sont présentes pour tous les vertices
 */
TEST(AppearanceTest, MaterialPropertiesStored) {
    // Créer genome avec propriétés matériau spécifiques
    Genome genome;
    genome.meta.id = "test-materials";
    
    Spine spine;
    spine.id = "spine-main";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spine.growthRules.curvatureSensitivity = 0.0;
    spine.appearance.color = {0.5, 0.5, 0.5};
    spine.appearance.roughness = 0.8; // Très rugueux
    spine.appearance.metallic = 0.2;  // Légèrement métallique
    genome.spines.push_back(spine);
    
    // Générer phénotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    ASSERT_GT(phenotype.vertexCount(), 0);
    
    // Vérifier que les propriétés matériau sont présentes
    EXPECT_EQ(phenotype.roughness().size(), phenotype.vertexCount()) 
        << "Roughness should be defined for all vertices";
    EXPECT_EQ(phenotype.metallic().size(), phenotype.vertexCount()) 
        << "Metallic should be defined for all vertices";
    
    // Vérifier que les valeurs sont proches des valeurs définies
    double avgRoughness = 0.0;
    double avgMetallic = 0.0;
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        avgRoughness += phenotype.roughness()[i];
        avgMetallic += phenotype.metallic()[i];
        
        // Vérifier que les valeurs sont dans [0,1]
        EXPECT_GE(phenotype.roughness()[i], 0.0);
        EXPECT_LE(phenotype.roughness()[i], 1.0);
        EXPECT_GE(phenotype.metallic()[i], 0.0);
        EXPECT_LE(phenotype.metallic()[i], 1.0);
    }
    avgRoughness /= phenotype.vertexCount();
    avgMetallic /= phenotype.vertexCount();
    
    EXPECT_NEAR(avgRoughness, 0.8, 0.15) << "Average roughness should be near defined value";
    EXPECT_NEAR(avgMetallic, 0.2, 0.15) << "Average metallic should be near defined value";
}

/**
 * @brief Test que tous les attributs d'apparence sont présents
 * 
 * Vérifie qu'un phénotype complet a colors, roughness, et metallic pour tous les vertices
 */
TEST(AppearanceTest, AllAttributesPresent) {
    // Créer genome complet avec spine et attachments
    Genome genome;
    genome.meta.id = "test-all-attributes";
    
    // Spine principal
    Spine spine;
    spine.id = "spine-main";
    spine.nodes = {
        {{0, 0, 0}, 0.1},
        {{0, 1, 0}, 0.1}
    };
    spine.growthRules.curvatureSensitivity = 0.0;
    spine.appearance.color = {0.3, 0.7, 0.2};
    spine.appearance.roughness = 0.6;
    spine.appearance.metallic = 0.1;
    spine.appearance.colorVariation = 0.1;
    genome.spines.push_back(spine);
    
    // Attachment
    Attachment attachment;
    attachment.id = "fin-left";
    attachment.type = "planar";
    attachment.parentNode = 1;
    attachment.orientation = {1, 0, 0};
    attachment.size = {0.2, 0.1};
    attachment.appearance.color = {0.6, 0.4, 0.3};
    attachment.appearance.roughness = 0.5;
    attachment.appearance.metallic = 0.0;
    genome.attachments.push_back(attachment);
    
    // Générer phénotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    ASSERT_GT(phenotype.vertexCount(), 0);
    
    // Vérifier que tous les attributs sont présents et cohérents
    EXPECT_EQ(phenotype.colors().size(), phenotype.vertexCount()) 
        << "Colors count mismatch";
    EXPECT_EQ(phenotype.normals().size(), phenotype.vertexCount()) 
        << "Normals count mismatch";
    EXPECT_EQ(phenotype.roughness().size(), phenotype.vertexCount()) 
        << "Roughness count mismatch";
    EXPECT_EQ(phenotype.metallic().size(), phenotype.vertexCount()) 
        << "Metallic count mismatch";
    
    // Vérifier qu'aucune valeur n'est invalide
    for (size_t i = 0; i < phenotype.vertexCount(); ++i) {
        const Color& c = phenotype.colors()[i];
        EXPECT_TRUE(c.x >= 0.0 && c.x <= 1.0) << "Color R out of range at vertex " << i;
        EXPECT_TRUE(c.y >= 0.0 && c.y <= 1.0) << "Color G out of range at vertex " << i;
        EXPECT_TRUE(c.z >= 0.0 && c.z <= 1.0) << "Color B out of range at vertex " << i;
        
        EXPECT_TRUE(phenotype.roughness()[i] >= 0.0 && phenotype.roughness()[i] <= 1.0) 
            << "Roughness out of range at vertex " << i;
        EXPECT_TRUE(phenotype.metallic()[i] >= 0.0 && phenotype.metallic()[i] <= 1.0) 
            << "Metallic out of range at vertex " << i;
    }
}

#endif  // Fin désactivation - ancien système SimpleDeveloper
