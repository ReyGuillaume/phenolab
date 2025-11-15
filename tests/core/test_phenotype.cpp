/**
 * @file test_phenotype.cpp
 * @brief Tests unitaires pour Phenotype et Developer (Phase 4.1)
 */

#include <gtest/gtest.h>
#include "core/Phenotype.h"
#include "core/Genome.h"
#include "developer/SimpleDeveloper.h"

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
// Tests SimpleDeveloper
// ========================================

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
