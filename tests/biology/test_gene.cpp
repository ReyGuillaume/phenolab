// test_gene.cpp - Google Test pour Gene (Phase 1.1)
#include <gtest/gtest.h>
#include "biology/Gene.h"

using namespace phenolab;

// Test de construction par défaut
TEST(GeneTest, DefaultConstruction) {
    Gene gene;
    EXPECT_FLOAT_EQ(gene.value, 0.0f);
    EXPECT_FLOAT_EQ(gene.mutability, 0.05f);
    EXPECT_FLOAT_EQ(gene.frequency, 0.01f);
    EXPECT_FLOAT_EQ(gene.minValue, 0.0f);
    EXPECT_FLOAT_EQ(gene.maxValue, 1.0f);
}

// Test de construction avec paramètres
TEST(GeneTest, ParameterizedConstruction) {
    Gene gene(0.7f, 0.1f, 0.05f, 0.2f, 0.9f);
    EXPECT_FLOAT_EQ(gene.value, 0.7f);
    EXPECT_FLOAT_EQ(gene.mutability, 0.1f);
    EXPECT_FLOAT_EQ(gene.frequency, 0.05f);
    EXPECT_FLOAT_EQ(gene.minValue, 0.2f);
    EXPECT_FLOAT_EQ(gene.maxValue, 0.9f);
}

// Test de mutation avec seed fixe
TEST(GeneTest, MutationDeterministic) {
    Gene gene(0.5f, 0.1f, 1.0f, 0.0f, 1.0f); // frequency=1.0 pour garantir mutation
    
    float originalValue = gene.value;
    std::mt19937 rng(42);
    
    gene.mutate(rng);
    
    // La valeur doit avoir changé
    EXPECT_NE(gene.value, originalValue);
    
    // Et doit rester dans les limites
    EXPECT_GE(gene.value, 0.0f);
    EXPECT_LE(gene.value, 1.0f);
}

// Test que la mutation respecte les limites
TEST(GeneTest, MutationClamping) {
    Gene gene(0.95f, 0.5f, 1.0f, 0.0f, 1.0f); // Proche de la limite max
    
    std::mt19937 rng(100);
    
    // Appliquer plusieurs mutations
    for (int i = 0; i < 100; ++i) {
        gene.mutate(rng);
        EXPECT_GE(gene.value, 0.0f);
        EXPECT_LE(gene.value, 1.0f);
    }
}

// Test de clone
TEST(GeneTest, Clone) {
    Gene original(0.6f, 0.08f, 0.03f, 0.1f, 0.9f);
    Gene cloned = original.clone();
    
    EXPECT_FLOAT_EQ(cloned.value, original.value);
    EXPECT_FLOAT_EQ(cloned.mutability, original.mutability);
    EXPECT_FLOAT_EQ(cloned.frequency, original.frequency);
    EXPECT_FLOAT_EQ(cloned.minValue, original.minValue);
    EXPECT_FLOAT_EQ(cloned.maxValue, original.maxValue);
}

// Test que frequency=0 empêche les mutations
TEST(GeneTest, NoMutationWhenFrequencyZero) {
    Gene gene(0.5f, 0.1f, 0.0f, 0.0f, 1.0f); // frequency=0
    
    float originalValue = gene.value;
    std::mt19937 rng(42);
    
    // Tenter plusieurs mutations
    for (int i = 0; i < 100; ++i) {
        gene.mutate(rng);
    }
    
    // La valeur ne doit pas avoir changé
    EXPECT_FLOAT_EQ(gene.value, originalValue);
}
