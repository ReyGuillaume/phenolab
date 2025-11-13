// test_geneblock.cpp - Google Test pour GeneBlock (Phase 1.1)
#include <gtest/gtest.h>
#include "biology/GeneBlock.h"
#include "biology/Gene.h"

using namespace phenolab;

// Test de construction
TEST(GeneBlockTest, Construction) {
    GeneBlock block;
    EXPECT_EQ(block.genes.size(), 0);
    EXPECT_FLOAT_EQ(block.block_mutability, 0.05f);
}

// Test d'ajout de gènes
TEST(GeneBlockTest, AddGenes) {
    Gene gene1(0.5f, 0.05f, 0.01f, 0.0f, 1.0f);
    Gene gene2(0.7f, 0.05f, 0.01f, 0.0f, 1.0f);
    
    GeneBlock block;
    block.addGene(&gene1);
    block.addGene(&gene2);
    
    EXPECT_EQ(block.genes.size(), 2);
}

// Test de mutation coordonnée
TEST(GeneBlockTest, CoordinatedMutation) {
    Gene gene1(0.5f, 0.05f, 1.0f, 0.0f, 1.0f); // frequency=1.0
    Gene gene2(0.5f, 0.05f, 1.0f, 0.0f, 1.0f);
    Gene gene3(0.5f, 0.05f, 1.0f, 0.0f, 1.0f);
    
    GeneBlock block;
    block.block_mutability = 0.1f;
    block.addGene(&gene1);
    block.addGene(&gene2);
    block.addGene(&gene3);
    
    float originalValue1 = gene1.value;
    float originalValue2 = gene2.value;
    float originalValue3 = gene3.value;
    
    std::mt19937 rng(42);
    block.mutate(rng);
    
    // Tous les gènes doivent avoir été affectés
    EXPECT_NE(gene1.value, originalValue1);
    EXPECT_NE(gene2.value, originalValue2);
    EXPECT_NE(gene3.value, originalValue3);
    
    // Et doivent rester dans les limites
    EXPECT_GE(gene1.value, 0.0f);
    EXPECT_LE(gene1.value, 1.0f);
    EXPECT_GE(gene2.value, 0.0f);
    EXPECT_LE(gene2.value, 1.0f);
    EXPECT_GE(gene3.value, 0.0f);
    EXPECT_LE(gene3.value, 1.0f);
}

// Test avec pointeur null (sécurité)
TEST(GeneBlockTest, NullPointerSafety) {
    GeneBlock block;
    block.addGene(nullptr);
    
    std::mt19937 rng(42);
    EXPECT_NO_THROW(block.mutate(rng));
}

// Test que block_mutability influence l'amplitude
TEST(GeneBlockTest, BlockMutabilityInfluence) {
    Gene gene1(0.5f, 0.05f, 1.0f, 0.0f, 1.0f);
    Gene gene2(0.5f, 0.05f, 1.0f, 0.0f, 1.0f);
    
    GeneBlock block1;
    block1.block_mutability = 0.01f; // Petite amplitude
    block1.addGene(&gene1);
    
    GeneBlock block2;
    block2.block_mutability = 0.5f; // Grande amplitude
    block2.addGene(&gene2);
    
    float originalValue1 = gene1.value;
    float originalValue2 = gene2.value;
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42); // Même seed
    
    block1.mutate(rng1);
    block2.mutate(rng2);
    
    float change1 = std::abs(gene1.value - originalValue1);
    float change2 = std::abs(gene2.value - originalValue2);
    
    // Le changement avec block_mutability plus élevé devrait être plus important
    // (statistiquement, pas garanti à chaque fois mais avec ce seed ça devrait fonctionner)
    EXPECT_GT(change2, change1 * 2.0f);
}
