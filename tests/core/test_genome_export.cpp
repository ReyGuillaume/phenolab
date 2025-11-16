/**
 * @file test_genome_export.cpp
 * @brief DEPRECATED - Tests unitaires pour génération et export de Genome (ancien système)
 * Phase 1.1 - Migration vers système Evo-Devo
 */

#if 0  // Désactivé - ancien système

#include <gtest/gtest.h>
// #include "core/Genome.h"  // Fichier supprimé
// #include "core/GenomeParser.h"  // Fichier supprimé
#include <fstream>
#include <cstdio>

using namespace PhenoLab;

// ========================================
// Tests genomeToJSON()
// ========================================

TEST(GenomeExportTest, ToJSONBasic) {
    Genome g;
    g.meta.id = "test_export";
    g.meta.generation = 5;
    g.meta.lineage = {"root", "gen1", "gen2"};
    
    std::string jsonStr = genomeToJSON(g, 2);
    
    EXPECT_FALSE(jsonStr.empty());
    EXPECT_NE(jsonStr.find("\"id\""), std::string::npos);
    EXPECT_NE(jsonStr.find("test_export"), std::string::npos);
    EXPECT_NE(jsonStr.find("\"generation\""), std::string::npos);
}

TEST(GenomeExportTest, ToJSONRoundtrip) {
    // Créer genome complet
    Genome original;
    original.meta.id = "roundtrip_test";
    original.meta.generation = 10;
    original.meta.lineage = {"ancestor1", "ancestor2"};
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.15});
    s.physicalConstraints.rigidity = 0.6;
    s.appearance.color = {0.8, 0.2, 0.3};
    original.spines.push_back(s);
    
    Organizer org;
    org.id = "org1";
    org.position = {0.5, 0.5, 0.5};
    org.radius = 0.4;
    org.intensity = 1.2;
    original.organizers.push_back(org);
    
    // Export vers JSON
    std::string jsonStr = genomeToJSON(original, 2);
    
    // Re-parser
    ParseResult result = GenomeParser::parseFromJSON(jsonStr);
    
    ASSERT_TRUE(result.isValid());
    ASSERT_TRUE(result.genome.has_value());
    
    Genome restored = result.genome.value();
    
    // Vérifier valeurs préservées
    EXPECT_EQ(restored.meta.id, original.meta.id);
    EXPECT_EQ(restored.meta.generation, original.meta.generation);
    EXPECT_EQ(restored.meta.lineage.size(), original.meta.lineage.size());
    
    ASSERT_EQ(restored.spines.size(), 1);
    EXPECT_EQ(restored.spines[0].id, "spine1");
    EXPECT_EQ(restored.spines[0].nodes.size(), 2);
    EXPECT_DOUBLE_EQ(restored.spines[0].nodes[1].radius, 0.15);
    EXPECT_DOUBLE_EQ(restored.spines[0].physicalConstraints.rigidity, 0.6);
    
    ASSERT_EQ(restored.organizers.size(), 1);
    EXPECT_EQ(restored.organizers[0].id, "org1");
    EXPECT_DOUBLE_EQ(restored.organizers[0].radius, 0.4);
}

TEST(GenomeExportTest, ToJSONIndentation) {
    Genome g;
    g.meta.id = "indent_test";
    
    std::string json2 = genomeToJSON(g, 2);
    std::string json4 = genomeToJSON(g, 4);
    
    // JSON avec indent=4 devrait être plus long
    EXPECT_GT(json4.length(), json2.length());
    
    // Les deux doivent être valides
    auto parsed2 = json::parse(json2);
    auto parsed4 = json::parse(json4);
    EXPECT_FALSE(parsed2.is_null());
    EXPECT_FALSE(parsed4.is_null());
}

// ========================================
// Tests createDefaultGenome()
// ========================================

TEST(GenomeExportTest, CreateDefaultGenomeValid) {
    Genome g = createDefaultGenome();
    
    // Vérifier meta
    EXPECT_FALSE(g.meta.id.empty());
    EXPECT_EQ(g.meta.generation, 0);
    EXPECT_FALSE(g.meta.lineage.empty());
    
    // Vérifier au moins 1 spine
    ASSERT_GT(g.spines.size(), 0);
    EXPECT_FALSE(g.spines[0].id.empty());
    EXPECT_GT(g.spines[0].nodes.size(), 0);
    
    // Vérifier au moins 1 organizer
    ASSERT_GT(g.organizers.size(), 0);
    EXPECT_FALSE(g.organizers[0].id.empty());
    
    // Vérifier valeurs physiques raisonnables
    EXPECT_GE(g.spines[0].physicalConstraints.rigidity, 0.0);
    EXPECT_LE(g.spines[0].physicalConstraints.rigidity, 1.0);
}

TEST(GenomeExportTest, DefaultGenomeParseable) {
    Genome g = createDefaultGenome();
    
    // Export vers JSON
    std::string jsonStr = genomeToJSON(g);
    
    // Parser doit réussir
    ParseResult result = GenomeParser::parseFromJSON(jsonStr);
    
    EXPECT_TRUE(result.isValid());
    EXPECT_FALSE(result.hasErrors());
    ASSERT_TRUE(result.genome.has_value());
}

TEST(GenomeExportTest, DefaultGenomeHasBasicElements) {
    Genome g = createDefaultGenome();
    
    // Vérifier spine avec plusieurs nodes
    ASSERT_GE(g.spines.size(), 1);
    EXPECT_GE(g.spines[0].nodes.size(), 2); // Au moins 2 nodes pour segment
    
    // Vérifier nodes progressifs (radius peut décroître)
    for (size_t i = 1; i < g.spines[0].nodes.size(); ++i) {
        // Position Y doit croître (spine vertical)
        EXPECT_GT(g.spines[0].nodes[i].pos.y, g.spines[0].nodes[i-1].pos.y);
    }
    
    // Vérifier organizer positionné
    EXPECT_GT(g.organizers[0].radius, 0.0);
    EXPECT_GT(g.organizers[0].intensity, 0.0);
    
    // Vérifier attachments si présents
    if (!g.attachments.empty()) {
        EXPECT_FALSE(g.attachments[0].id.empty());
        EXPECT_GE(g.attachments[0].parentNode, 0);
    }
}

// ========================================
// Tests saveGenomeToFile() / loadGenomeFromFile()
// ========================================

TEST(GenomeExportTest, SaveAndLoadFile) {
    Genome original = createDefaultGenome();
    original.meta.id = "file_test";
    
    std::string filename = "test_genome_save.json";
    
    // Sauvegarder
    bool saved = saveGenomeToFile(filename, original);
    ASSERT_TRUE(saved);
    
    // Vérifier fichier existe
    std::ifstream check(filename);
    ASSERT_TRUE(check.good());
    check.close();
    
    // Charger
    Genome loaded = loadGenomeFromFile(filename);
    
    // Vérifier contenu
    EXPECT_EQ(loaded.meta.id, "file_test");
    EXPECT_EQ(loaded.spines.size(), original.spines.size());
    EXPECT_EQ(loaded.organizers.size(), original.organizers.size());
    
    // Nettoyer
    std::remove(filename.c_str());
}

TEST(GenomeExportTest, SaveInvalidPath) {
    Genome g = createDefaultGenome();
    
    // Chemin invalide (répertoire inexistant)
    std::string invalidPath = "/nonexistent_directory_12345/test.json";
    
    bool saved = saveGenomeToFile(invalidPath, g);
    EXPECT_FALSE(saved);
}

TEST(GenomeExportTest, LoadNonexistentFile) {
    std::string nonexistent = "file_that_does_not_exist_xyz.json";
    
    EXPECT_THROW({
        Genome g = loadGenomeFromFile(nonexistent);
    }, std::runtime_error);
}

TEST(GenomeExportTest, SaveLoadPreservesAllData) {
    // Créer genome avec données variées
    Genome original;
    original.meta.id = "complete_test";
    original.meta.generation = 42;
    original.meta.lineage = {"a", "b", "c"};
    
    original.evolution.heritability.parameterWeight = 0.87;
    original.evolution.heritability.crossoverProb = 0.65;
    
    Spine s;
    s.id = "spine_test";
    s.nodes.push_back(SpineNode{{1.0, 2.0, 3.0}, 0.25});
    s.nodes.push_back(SpineNode{{1.5, 2.5, 3.5}, 0.20});
    s.growthRules.elongationRate = 0.75;
    s.growthRules.branchingProbability = 0.4;
    s.physicalConstraints.rigidity = 0.82;
    s.physicalConstraints.maxBendAngle = 37.5;
    s.appearance.color = {0.1, 0.2, 0.3};
    s.appearance.roughness = 0.45;
    original.spines.push_back(s);
    
    Attachment att;
    att.id = "att_test";
    att.type = "cylindrical";
    att.parentNode = 0;
    att.orientation = {0.5, 0.5, 0.0};
    att.size = {0.15, 0.25};
    att.physicalConstraints.elasticity = 0.73;
    original.attachments.push_back(att);
    
    CorrelatedBlock cb;
    cb.id = 5;
    cb.members = {"spine_test", "attachments[0]"};
    cb.mutationCoupling = 0.55;
    original.correlatedBlocks.push_back(cb);
    
    std::string filename = "test_complete_roundtrip.json";
    
    // Sauvegarder
    ASSERT_TRUE(saveGenomeToFile(filename, original));
    
    // Charger
    Genome loaded = loadGenomeFromFile(filename);
    
    // Vérifier toutes les données
    EXPECT_EQ(loaded.meta.id, original.meta.id);
    EXPECT_EQ(loaded.meta.generation, original.meta.generation);
    EXPECT_EQ(loaded.meta.lineage, original.meta.lineage);
    
    EXPECT_DOUBLE_EQ(loaded.evolution.heritability.parameterWeight, 
                     original.evolution.heritability.parameterWeight);
    EXPECT_DOUBLE_EQ(loaded.evolution.heritability.crossoverProb,
                     original.evolution.heritability.crossoverProb);
    
    ASSERT_EQ(loaded.spines.size(), 1);
    EXPECT_EQ(loaded.spines[0].id, "spine_test");
    EXPECT_EQ(loaded.spines[0].nodes.size(), 2);
    EXPECT_DOUBLE_EQ(loaded.spines[0].nodes[0].pos.x, 1.0);
    EXPECT_DOUBLE_EQ(loaded.spines[0].nodes[0].radius, 0.25);
    EXPECT_DOUBLE_EQ(loaded.spines[0].growthRules.elongationRate, 0.75);
    EXPECT_DOUBLE_EQ(loaded.spines[0].physicalConstraints.rigidity, 0.82);
    EXPECT_DOUBLE_EQ(loaded.spines[0].appearance.roughness, 0.45);
    
    ASSERT_EQ(loaded.attachments.size(), 1);
    EXPECT_EQ(loaded.attachments[0].id, "att_test");
    EXPECT_EQ(loaded.attachments[0].type, "cylindrical");
    EXPECT_DOUBLE_EQ(loaded.attachments[0].size[0], 0.15);
    
    ASSERT_EQ(loaded.correlatedBlocks.size(), 1);
    EXPECT_EQ(loaded.correlatedBlocks[0].id, 5);
    EXPECT_DOUBLE_EQ(loaded.correlatedBlocks[0].mutationCoupling, 0.55);
    
    // Nettoyer
    std::remove(filename.c_str());
}

TEST(GenomeExportTest, LoadRealExampleFile) {
    // Tenter de charger le fichier example si disponible
    std::string examplePath = "../examples/simple_creature_001.json";
    
    std::ifstream check(examplePath);
    if (!check.good()) {
        // Fichier non disponible en test, skip
        GTEST_SKIP() << "Example file not found: " << examplePath;
        return;
    }
    check.close();
    
    // Charger
    Genome g = loadGenomeFromFile(examplePath);
    
    // Vérifier structure basique
    EXPECT_FALSE(g.meta.id.empty());
    EXPECT_GE(g.spines.size(), 1);
    
    // Vérifier export/reimport identique
    std::string jsonStr = genomeToJSON(g);
    ParseResult result = GenomeParser::parseFromJSON(jsonStr);
    EXPECT_TRUE(result.isValid());
}

#endif  // Fin désactivation - ancien système
