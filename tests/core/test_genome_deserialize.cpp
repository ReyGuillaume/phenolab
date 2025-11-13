// test_genome_deserialize.cpp - Tests de désérialisation (Phase 1.2)
#include <gtest/gtest.h>
#include "core/Genome.h"
#include <fstream>

using namespace phenolab;

// Test de désérialisation JSON simple
TEST(GenomeDeserializeTest, DeserializeJSONSimple) {
    std::string json = R"({
        "mutationRate": 0.03,
        "mutationAmplitude": 0.15,
        "genes": {
            "growth_bias": {
                "value": 0.8,
                "mutability": 0.05,
                "frequency": 0.02,
                "minValue": 0.0,
                "maxValue": 1.0
            },
            "symmetry_factor": {
                "value": 0.9,
                "mutability": 0.05,
                "frequency": 0.01,
                "minValue": 0.0,
                "maxValue": 1.0
            }
        }
    })";
    
    Genome genome;
    EXPECT_TRUE(genome.deserialize(json));
    
    EXPECT_FLOAT_EQ(genome.mutationRate, 0.03f);
    EXPECT_FLOAT_EQ(genome.mutationAmplitude, 0.15f);
    EXPECT_EQ(genome.genes.size(), 2);
    EXPECT_TRUE(genome.hasGene("growth_bias"));
    EXPECT_TRUE(genome.hasGene("symmetry_factor"));
    EXPECT_FLOAT_EQ(genome.getGene("growth_bias").value, 0.8f);
    EXPECT_FLOAT_EQ(genome.getGene("symmetry_factor").value, 0.9f);
}

// Test de désérialisation depuis fichier Laminaria.json
TEST(GenomeDeserializeTest, DeserializeLaminariaJSON) {
    std::ifstream file("/Users/guillaume/master/phenolab/examples/Laminaria.json");
    if (!file.is_open()) {
        GTEST_SKIP() << "Fichier Laminaria.json non trouvé";
    }
    
    std::string json((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();
    
    Genome genome;
    EXPECT_TRUE(genome.deserialize(json));
    
    // Vérifier les gènes principaux conformes à GENOME.md
    EXPECT_TRUE(genome.hasGene("growth_bias"));
    EXPECT_TRUE(genome.hasGene("symmetry_factor"));
    EXPECT_TRUE(genome.hasGene("pigment_green"));
    
    EXPECT_FLOAT_EQ(genome.getGene("growth_bias").value, 0.8f);
    EXPECT_FLOAT_EQ(genome.getGene("symmetry_factor").value, 0.9f);
    EXPECT_FLOAT_EQ(genome.getGene("pigment_green").value, 0.8f);
}

// Test de désérialisation format texte
TEST(GenomeDeserializeTest, DeserializeText) {
    std::string text = R"(
        mutationRate=0.025
        mutationAmplitude=0.12
        growth_bias=0.7
        symmetry_factor=0.85
        branching_intensity=0.3
    )";
    
    Genome genome;
    EXPECT_TRUE(genome.deserializeText(text));
    
    EXPECT_FLOAT_EQ(genome.mutationRate, 0.025f);
    EXPECT_FLOAT_EQ(genome.mutationAmplitude, 0.12f);
    EXPECT_EQ(genome.genes.size(), 3);
    EXPECT_TRUE(genome.hasGene("growth_bias"));
    EXPECT_FLOAT_EQ(genome.getGene("growth_bias").value, 0.7f);
}

// Test format texte avec commentaires
TEST(GenomeDeserializeTest, DeserializeTextWithComments) {
    std::string text = R"(
        # Configuration du génome
        growth_bias=0.8  # Croissance verticale
        symmetry_factor=0.9
        # Ligne ignorée
        branching_intensity=0.1
    )";
    
    Genome genome;
    EXPECT_TRUE(genome.deserializeText(text));
    
    EXPECT_EQ(genome.genes.size(), 3);
    EXPECT_TRUE(genome.hasGene("growth_bias"));
    EXPECT_TRUE(genome.hasGene("symmetry_factor"));
    EXPECT_TRUE(genome.hasGene("branching_intensity"));
}

// Test avec JSON vide
TEST(GenomeDeserializeTest, DeserializeEmptyJSON) {
    std::string json = R"({})";
    
    Genome genome;
    EXPECT_FALSE(genome.deserialize(json));
}

// Test avec texte vide
TEST(GenomeDeserializeTest, DeserializeEmptyText) {
    std::string text = "";
    
    Genome genome;
    EXPECT_FALSE(genome.deserializeText(text));
}

// Test avec JSON malformé
TEST(GenomeDeserializeTest, DeserializeMalformedJSON) {
    std::string json = R"(this is not json at all)";
    
    Genome genome;
    EXPECT_FALSE(genome.deserialize(json));
}

// Test serialize puis deserialize (round-trip)
TEST(GenomeDeserializeTest, SerializeDeserializeRoundTrip) {
    Genome original;
    original.addGene("test_gene1", Gene(0.6f, 0.05f, 0.01f, 0.0f, 1.0f));
    original.addGene("test_gene2", Gene(0.4f, 0.03f, 0.02f, 0.0f, 1.0f));
    original.mutationRate = 0.025f;
    
    std::string json = original.serialize();
    
    Genome loaded;
    EXPECT_TRUE(loaded.deserialize(json));
    
    EXPECT_FLOAT_EQ(loaded.mutationRate, 0.025f);
    EXPECT_TRUE(loaded.hasGene("test_gene1"));
    EXPECT_TRUE(loaded.hasGene("test_gene2"));
    EXPECT_FLOAT_EQ(loaded.getGene("test_gene1").value, 0.6f);
    EXPECT_FLOAT_EQ(loaded.getGene("test_gene2").value, 0.4f);
}
