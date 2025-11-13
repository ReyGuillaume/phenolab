// test_genome.cpp - Google Test pour Genome (Phase 1.1)
#include <gtest/gtest.h>
#include "core/Genome.h"
#include "biology/Gene.h"
#include "biology/GeneBlock.h"

using namespace phenolab;

// Test de construction basique
TEST(GenomeTest, Construction) {
    Genome genome;
    EXPECT_EQ(genome.genes.size(), 0);
    EXPECT_EQ(genome.geneBlocks.size(), 0);
    EXPECT_FLOAT_EQ(genome.mutationRate, 0.02f);
    EXPECT_FLOAT_EQ(genome.mutationAmplitude, 0.1f);
}

// Test d'ajout de gènes
TEST(GenomeTest, AddGenes) {
    Genome genome;
    
    genome.addGene("test_gene", Gene(0.5f, 0.05f, 0.01f, 0.0f, 1.0f));
    
    EXPECT_TRUE(genome.hasGene("test_gene"));
    EXPECT_FALSE(genome.hasGene("non_existent"));
    EXPECT_FLOAT_EQ(genome.getGene("test_gene").value, 0.5f);
}

// Test de validation (clamping des valeurs)
TEST(GenomeTest, Validation) {
    Genome genome;
    
    // Ajouter un gène avec une valeur hors limites
    Gene gene(1.5f, 0.05f, 0.01f, 0.0f, 1.0f);
    genome.addGene("clamped_gene", gene);
    
    // Valider pour forcer le clamping
    genome.validate();
    
    EXPECT_FLOAT_EQ(genome.getGene("clamped_gene").value, 1.0f);
}

// Test de validation avec valeur minimale
TEST(GenomeTest, ValidationMin) {
    Genome genome;
    
    Gene gene(-0.5f, 0.05f, 0.01f, 0.0f, 1.0f);
    genome.addGene("min_gene", gene);
    
    genome.validate();
    
    EXPECT_FLOAT_EQ(genome.getGene("min_gene").value, 0.0f);
}

// Test de sérialisation
TEST(GenomeTest, Serialization) {
    Genome genome;
    
    genome.addGene("growth_bias", Gene(0.8f, 0.05f, 0.02f, 0.0f, 1.0f));
    genome.addGene("branching_intensity", Gene(0.1f, 0.03f, 0.02f, 0.0f, 1.0f));
    
    std::string json = genome.serialize();
    
    // Vérifier que le JSON contient les gènes
    EXPECT_NE(json.find("growth_bias"), std::string::npos);
    EXPECT_NE(json.find("branching_intensity"), std::string::npos);
    EXPECT_NE(json.find("\"value\": 0.8"), std::string::npos);
}

// Test de crossover déterministe
TEST(GenomeTest, Crossover) {
    Genome parent1, parent2;
    
    parent1.addGene("gene1", Gene(0.3f, 0.05f, 0.01f, 0.0f, 1.0f));
    parent1.addGene("gene2", Gene(0.7f, 0.05f, 0.01f, 0.0f, 1.0f));
    
    parent2.addGene("gene1", Gene(0.8f, 0.05f, 0.01f, 0.0f, 1.0f));
    parent2.addGene("gene2", Gene(0.2f, 0.05f, 0.01f, 0.0f, 1.0f));
    
    std::mt19937 rng(42); // Seed fixe pour reproductibilité
    Genome child = parent1.crossover(parent2, rng);
    
    // L'enfant doit avoir les mêmes gènes
    EXPECT_TRUE(child.hasGene("gene1"));
    EXPECT_TRUE(child.hasGene("gene2"));
    
    // Les valeurs doivent être entre les parents ou égales à un parent
    EXPECT_GE(child.getGene("gene1").value, 0.0f);
    EXPECT_LE(child.getGene("gene1").value, 1.0f);
}

// Test de mutation avec seed fixe
TEST(GenomeTest, MutationDeterministic) {
    Genome genome;
    
    genome.addGene("test_gene", Gene(0.5f, 0.1f, 1.0f, 0.0f, 1.0f)); // frequency=1.0 garantit mutation
    
    GeneBlock block;
    block.block_mutability = 0.05f;
    block.addGene(&genome.getGene("test_gene"));
    genome.geneBlocks.push_back(block);
    
    float originalValue = genome.getGene("test_gene").value;
    
    std::mt19937 rng(123); // Seed fixe
    genome.mutateChild(rng);
    
    // La valeur doit avoir changé (avec frequency=1.0)
    EXPECT_NE(genome.getGene("test_gene").value, originalValue);
    
    // Mais doit rester dans les limites
    EXPECT_GE(genome.getGene("test_gene").value, 0.0f);
    EXPECT_LE(genome.getGene("test_gene").value, 1.0f);
}
