// test_genome.cpp - Google Test pour Genome (Phase 0.2)
#include <gtest/gtest.h>
#include "../../src/core/Genome.h"

using namespace PhenoLab;

// Test de construction basique
TEST(GenomeTest, Construction) {
    Genome genome;
    // Genome is now a struct, constructor is implicit
    EXPECT_TRUE(genome.meta.id.empty());
}

// Test placeholder pour la Phase 1
TEST(GenomeTest, PlaceholderForPhase1) {
    // Ce test sera étendu en Phase 1 avec la vraie implémentation
    SUCCEED();
}
