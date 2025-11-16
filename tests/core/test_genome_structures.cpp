/**
 * @file test_genome_structures.cpp
 * @brief DEPRECATED - Tests pour les structures Genome V7 (ancien système)
 * Phase 1.1 - Migration vers système Evo-Devo
 */

#if 0  // Désactivé - ancien système

#include <gtest/gtest.h>
// #include "../../src/core/Genome.h"  // Fichier supprimé
// #include "../../src/core/GenomeTypes.h"  // Fichier supprimé
#include <nlohmann/json.hpp>

using namespace PhenoLab;
using json = nlohmann::json;

// ========================================
// Tests Vec3 (fondation)
// ========================================

TEST(Vec3Test, Construction) {
    Vec3 v1;
    EXPECT_DOUBLE_EQ(v1.x, 0.0);
    EXPECT_DOUBLE_EQ(v1.y, 0.0);
    EXPECT_DOUBLE_EQ(v1.z, 0.0);

    Vec3 v2(1.0, 2.0, 3.0);
    EXPECT_DOUBLE_EQ(v2.x, 1.0);
    EXPECT_DOUBLE_EQ(v2.y, 2.0);
    EXPECT_DOUBLE_EQ(v2.z, 3.0);
}

TEST(Vec3Test, ArithmeticOperators) {
    Vec3 a(1.0, 2.0, 3.0);
    Vec3 b(4.0, 5.0, 6.0);

    Vec3 sum = a + b;
    EXPECT_DOUBLE_EQ(sum.x, 5.0);
    EXPECT_DOUBLE_EQ(sum.y, 7.0);
    EXPECT_DOUBLE_EQ(sum.z, 9.0);

    Vec3 diff = b - a;
    EXPECT_DOUBLE_EQ(diff.x, 3.0);
    EXPECT_DOUBLE_EQ(diff.y, 3.0);
    EXPECT_DOUBLE_EQ(diff.z, 3.0);

    Vec3 scaled = a * 2.0;
    EXPECT_DOUBLE_EQ(scaled.x, 2.0);
    EXPECT_DOUBLE_EQ(scaled.y, 4.0);
    EXPECT_DOUBLE_EQ(scaled.z, 6.0);
}

TEST(Vec3Test, DotProduct) {
    Vec3 a(1.0, 2.0, 3.0);
    Vec3 b(4.0, 5.0, 6.0);
    
    double result = a.dot(b);
    EXPECT_DOUBLE_EQ(result, 1.0*4.0 + 2.0*5.0 + 3.0*6.0);  // 32.0
}

TEST(Vec3Test, CrossProduct) {
    Vec3 x(1.0, 0.0, 0.0);
    Vec3 y(0.0, 1.0, 0.0);
    
    Vec3 z = x.cross(y);
    EXPECT_DOUBLE_EQ(z.x, 0.0);
    EXPECT_DOUBLE_EQ(z.y, 0.0);
    EXPECT_DOUBLE_EQ(z.z, 1.0);
}

TEST(Vec3Test, Length) {
    Vec3 v(3.0, 4.0, 0.0);
    EXPECT_DOUBLE_EQ(v.length(), 5.0);
    EXPECT_DOUBLE_EQ(v.lengthSquared(), 25.0);
}

TEST(Vec3Test, Normalization) {
    Vec3 v(3.0, 4.0, 0.0);
    Vec3 n = v.normalized();
    
    EXPECT_NEAR(n.length(), 1.0, 1e-10);
    EXPECT_NEAR(n.x, 0.6, 1e-10);
    EXPECT_NEAR(n.y, 0.8, 1e-10);
}

TEST(Vec3Test, JSONSerialization) {
    Vec3 original(1.5, 2.5, 3.5);
    
    json j = original;
    Vec3 restored = j.get<Vec3>();
    
    EXPECT_DOUBLE_EQ(restored.x, original.x);
    EXPECT_DOUBLE_EQ(restored.y, original.y);
    EXPECT_DOUBLE_EQ(restored.z, original.z);
}

// ========================================
// Tests structures évolutives
// ========================================

TEST(MetaTest, DefaultConstruction) {
    Meta meta;
    EXPECT_TRUE(meta.id.empty());
    EXPECT_EQ(meta.generation, 0);
    EXPECT_TRUE(meta.lineage.empty());
}

TEST(MetaTest, JSONRoundtrip) {
    Meta original;
    original.id = "creature-001";
    original.generation = 5;
    original.lineage = {"parent-A", "parent-B"};
    
    json j = original;
    Meta restored = j.get<Meta>();
    
    EXPECT_EQ(restored.id, "creature-001");
    EXPECT_EQ(restored.generation, 5);
    ASSERT_EQ(restored.lineage.size(), 2);
    EXPECT_EQ(restored.lineage[0], "parent-A");
}

TEST(HeritabilityTest, JSONRoundtrip) {
    Heritability h;
    h.parameterWeight = 0.8;
    h.structuralMutationProb = 0.05;
    h.crossoverProb = 0.3;
    
    json j = h;
    Heritability restored = j.get<Heritability>();
    
    EXPECT_DOUBLE_EQ(restored.parameterWeight, 0.8);
    EXPECT_DOUBLE_EQ(restored.structuralMutationProb, 0.05);
    EXPECT_DOUBLE_EQ(restored.crossoverProb, 0.3);
}

TEST(EvolutionTest, CompleteRoundtrip) {
    Evolution evo;
    evo.heritability.parameterWeight = 0.9;
    evo.mutationOperators.numericPerturb.sigmaFactor = 1.5;
    evo.recombination.method = "uniform";
    
    json j = evo;
    Evolution restored = j.get<Evolution>();
    
    EXPECT_DOUBLE_EQ(restored.heritability.parameterWeight, 0.9);
    EXPECT_DOUBLE_EQ(restored.mutationOperators.numericPerturb.sigmaFactor, 1.5);
    EXPECT_EQ(restored.recombination.method, "uniform");
}

TEST(GlobalGradientsTest, JSONRoundtrip) {
    GlobalGradients grad;
    grad.AP.value = 0.7;
    grad.DV.mutationRate = 0.02;
    grad.LR.mutationMagnitude = 0.1;
    
    json j = grad;
    GlobalGradients restored = j.get<GlobalGradients>();
    
    EXPECT_DOUBLE_EQ(restored.AP.value, 0.7);
    EXPECT_DOUBLE_EQ(restored.DV.mutationRate, 0.02);
    EXPECT_DOUBLE_EQ(restored.LR.mutationMagnitude, 0.1);
}

// ========================================
// Tests structures morphologiques
// ========================================

TEST(OrganizerTest, JSONRoundtrip) {
    Organizer org;
    org.id = "org-head";
    org.position = Vec3(0.5, 0.5, 0.5);
    org.radius = 0.2;
    org.intensity = 1.5;
    
    json j = org;
    Organizer restored = j.get<Organizer>();
    
    EXPECT_EQ(restored.id, "org-head");
    EXPECT_DOUBLE_EQ(restored.position.x, 0.5);
    EXPECT_DOUBLE_EQ(restored.radius, 0.2);
    EXPECT_DOUBLE_EQ(restored.intensity, 1.5);
}

TEST(SpineNodeTest, JSONRoundtrip) {
    SpineNode node;
    node.pos = Vec3(1.0, 2.0, 3.0);
    node.radius = 0.15;
    
    json j = node;
    SpineNode restored = j.get<SpineNode>();
    
    EXPECT_DOUBLE_EQ(restored.pos.x, 1.0);
    EXPECT_DOUBLE_EQ(restored.pos.y, 2.0);
    EXPECT_DOUBLE_EQ(restored.radius, 0.15);
}

TEST(SpineTest, MultiNodeSerialization) {
    Spine spine;
    spine.id = "spine-main";
    spine.nodes.push_back({Vec3(0, 0, 0), 0.2});
    spine.nodes.push_back({Vec3(1, 0, 0), 0.15});
    spine.nodes.push_back({Vec3(2, 0, 0), 0.1});
    spine.growthRules.elongationRate = 1.2;
    spine.appearance.color = Vec3(1.0, 0.5, 0.2);
    
    json j = spine;
    Spine restored = j.get<Spine>();
    
    EXPECT_EQ(restored.id, "spine-main");
    ASSERT_EQ(restored.nodes.size(), 3);
    EXPECT_DOUBLE_EQ(restored.nodes[1].pos.x, 1.0);
    EXPECT_DOUBLE_EQ(restored.growthRules.elongationRate, 1.2);
    EXPECT_DOUBLE_EQ(restored.appearance.color.x, 1.0);  // Color is Vec3 (x=r, y=g, z=b)
}

TEST(AttachmentTest, JSONRoundtrip) {
    Attachment att;
    att.id = "fin-left";
    att.type = "planar";
    att.parentNode = 5;
    att.orientation = Vec3(0, 1, 0);
    att.size = {0.3, 0.2};
    
    json j = att;
    Attachment restored = j.get<Attachment>();
    
    EXPECT_EQ(restored.id, "fin-left");
    EXPECT_EQ(restored.type, "planar");
    EXPECT_EQ(restored.parentNode, 5);
    EXPECT_DOUBLE_EQ(restored.orientation.y, 1.0);
    EXPECT_DOUBLE_EQ(restored.size[0], 0.3);
}

// ========================================
// Tests structures de cohérence
// ========================================

TEST(CorrelatedBlockTest, JSONRoundtrip) {
    CorrelatedBlock block;
    block.id = 42;
    block.members = {"spine-main", "organizers[0]", "attachments[1]"};
    block.mutationCoupling = 0.8;
    
    json j = block;
    CorrelatedBlock restored = j.get<CorrelatedBlock>();
    
    EXPECT_EQ(restored.id, 42);
    ASSERT_EQ(restored.members.size(), 3);
    EXPECT_EQ(restored.members[1], "organizers[0]");
    EXPECT_DOUBLE_EQ(restored.mutationCoupling, 0.8);
}

TEST(MultiScaleTest, JSONRoundtrip) {
    MultiScale ms;
    ms.macro = {"spine-main"};
    ms.meso = {"organizers[0]", "organizers[1]"};
    ms.micro = {"attachments[0]"};
    
    json j = ms;
    MultiScale restored = j.get<MultiScale>();
    
    ASSERT_EQ(restored.macro.size(), 1);
    ASSERT_EQ(restored.meso.size(), 2);
    ASSERT_EQ(restored.micro.size(), 1);
    EXPECT_EQ(restored.meso[0], "organizers[0]");
}

// ========================================
// Test Genome complet
// ========================================

TEST(GenomeTest, CompleteStructure) {
    Genome genome;
    
    genome.meta.id = "test-creature";
    genome.meta.generation = 10;
    
    genome.globalGradients.AP.value = 0.6;
    
    Organizer org;
    org.id = "org-1";
    org.position = Vec3(0, 0, 0);
    genome.organizers.push_back(org);
    
    Spine spine;
    spine.id = "spine-main";
    spine.nodes.push_back({Vec3(0, 0, 0), 0.2});
    spine.nodes.push_back({Vec3(1, 0, 0), 0.15});
    genome.spines.push_back(spine);
    
    EXPECT_EQ(genome.meta.id, "test-creature");
    EXPECT_EQ(genome.organizers.size(), 1);
    EXPECT_EQ(genome.spines.size(), 1);
    EXPECT_EQ(genome.spines[0].nodes.size(), 2);
}

TEST(GenomeTest, FullJSONRoundtrip) {
    Genome original;
    original.meta.id = "creature-007";
    original.meta.generation = 3;
    original.meta.lineage = {"parent-A"};
    
    original.evolution.heritability.parameterWeight = 0.95;
    original.evolution.mutationOperators.swapProb = 0.01;
    original.evolution.recombination.method = "twoPoint";
    
    original.globalGradients.AP.value = 0.5;
    original.globalGradients.DV.mutationRate = 0.02;
    
    Organizer org1;
    org1.id = "org-head";
    org1.position = Vec3(0.5, 0.5, 0.5);
    org1.radius = 0.15;
    original.organizers.push_back(org1);
    
    Spine spine;
    spine.id = "spine-body";
    spine.nodes.push_back({Vec3(0, 0, 0), 0.2});
    spine.nodes.push_back({Vec3(1, 0, 0), 0.18});
    spine.nodes.push_back({Vec3(2, 0, 0), 0.15});
    spine.growthRules.elongationRate = 1.1;
    spine.appearance.color = Vec3(0.8, 0.6, 0.4);
    original.spines.push_back(spine);
    
    Attachment att;
    att.id = "fin-dorsal";
    att.type = "planar";
    att.parentNode = 1;
    att.orientation = Vec3(0, 1, 0);
    att.size = {0.3, 0.2};
    original.attachments.push_back(att);
    
    CorrelatedBlock block;
    block.id = 1;
    block.members = {"spine-body", "fin-dorsal"};
    block.mutationCoupling = 0.7;
    original.correlatedBlocks.push_back(block);
    
    original.multiScale.macro = {"spine-body"};
    original.multiScale.meso = {"org-head"};
    original.multiScale.micro = {"fin-dorsal"};
    
    // Sérialisation
    json j = original;
    
    // Désérialisation
    Genome restored = j.get<Genome>();
    
    // Vérifications
    EXPECT_EQ(restored.meta.id, "creature-007");
    EXPECT_EQ(restored.meta.generation, 3);
    ASSERT_EQ(restored.meta.lineage.size(), 1);
    
    EXPECT_DOUBLE_EQ(restored.evolution.heritability.parameterWeight, 0.95);
    EXPECT_DOUBLE_EQ(restored.evolution.mutationOperators.swapProb, 0.01);
    EXPECT_EQ(restored.evolution.recombination.method, "twoPoint");
    
    EXPECT_DOUBLE_EQ(restored.globalGradients.AP.value, 0.5);
    EXPECT_DOUBLE_EQ(restored.globalGradients.DV.mutationRate, 0.02);
    
    ASSERT_EQ(restored.organizers.size(), 1);
    EXPECT_EQ(restored.organizers[0].id, "org-head");
    EXPECT_DOUBLE_EQ(restored.organizers[0].position.x, 0.5);
    
    ASSERT_EQ(restored.spines.size(), 1);
    EXPECT_EQ(restored.spines[0].id, "spine-body");
    ASSERT_EQ(restored.spines[0].nodes.size(), 3);
    EXPECT_DOUBLE_EQ(restored.spines[0].nodes[1].radius, 0.18);
    EXPECT_DOUBLE_EQ(restored.spines[0].appearance.color.y, 0.6);  // Color is Vec3 (x=r, y=g, z=b)
    
    ASSERT_EQ(restored.attachments.size(), 1);
    EXPECT_EQ(restored.attachments[0].id, "fin-dorsal");
    EXPECT_EQ(restored.attachments[0].parentNode, 1);
    
    ASSERT_EQ(restored.correlatedBlocks.size(), 1);
    EXPECT_EQ(restored.correlatedBlocks[0].id, 1);
    ASSERT_EQ(restored.correlatedBlocks[0].members.size(), 2);
    
    ASSERT_EQ(restored.multiScale.macro.size(), 1);
    ASSERT_EQ(restored.multiScale.meso.size(), 1);
    ASSERT_EQ(restored.multiScale.micro.size(), 1);
}

// ========================================
// Tests cas limites
// ========================================

TEST(GenomeTest, EmptyGenome) {
    Genome empty;
    
    json j = empty;
    Genome restored = j.get<Genome>();
    
    EXPECT_TRUE(restored.meta.id.empty());
    EXPECT_EQ(restored.meta.generation, 0);
    EXPECT_TRUE(restored.organizers.empty());
    EXPECT_TRUE(restored.spines.empty());
    EXPECT_TRUE(restored.attachments.empty());
}

TEST(GenomeTest, LargeSpineChain) {
    Genome genome;
    genome.meta.id = "long-creature";
    
    Spine longSpine;
    longSpine.id = "spine-long";
    
    // 100 nodes
    for (int i = 0; i < 100; ++i) {
        SpineNode node;
        node.pos = Vec3(static_cast<double>(i), 0, 0);
        node.radius = 0.2 - (i * 0.001);  // Décroissant
        longSpine.nodes.push_back(node);
    }
    
    genome.spines.push_back(longSpine);
    
    json j = genome;
    Genome restored = j.get<Genome>();
    
    ASSERT_EQ(restored.spines.size(), 1);
    ASSERT_EQ(restored.spines[0].nodes.size(), 100);
    EXPECT_DOUBLE_EQ(restored.spines[0].nodes[50].pos.x, 50.0);
    EXPECT_NEAR(restored.spines[0].nodes[50].radius, 0.15, 1e-10);
}

TEST(GenomeTest, MultipleAttachments) {
    Genome genome;
    
    Spine spine;
    spine.id = "spine-multi";
    spine.nodes.push_back({Vec3(0, 0, 0), 0.2});
    spine.nodes.push_back({Vec3(1, 0, 0), 0.2});
    spine.nodes.push_back({Vec3(2, 0, 0), 0.2});
    genome.spines.push_back(spine);
    
    // 10 attachments sur différents nodes
    for (int i = 0; i < 10; ++i) {
        Attachment att;
        att.id = "att-" + std::to_string(i);
        att.type = (i % 2 == 0) ? "planar" : "cylindrical";
        att.parentNode = i % 3;  // Répartis sur les 3 nodes
        att.orientation = Vec3(0, 1, 0);
        genome.attachments.push_back(att);
    }
    
    json j = genome;
    Genome restored = j.get<Genome>();
    
    ASSERT_EQ(restored.attachments.size(), 10);
    EXPECT_EQ(restored.attachments[0].type, "planar");
    EXPECT_EQ(restored.attachments[1].type, "cylindrical");
    EXPECT_EQ(restored.attachments[5].parentNode, 2);
}

#endif  // Fin désactivation - ancien système
