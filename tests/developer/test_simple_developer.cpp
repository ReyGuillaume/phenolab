// test_simple_developer.cpp - Phase 2.1 SimpleDeveloper tests
#include <gtest/gtest.h>
#include "developer/SimpleDeveloper.h"
#include "utils/GenomeFactory.h"
#include <random>
#include <cmath>

using namespace phenolab;

// Test: develop() produit un phénotype valide
TEST(SimpleDeveloper, ProducesValidPhenotype) {
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    EXPECT_GT(phenotype.nodes.size(), 0);
    EXPECT_TRUE(phenotype.isValid());
}

// Test: tous les nœuds ont des positions finies
TEST(SimpleDeveloper, AllNodesHaveFinitePositions) {
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    for (const auto& node : phenotype.nodes) {
        EXPECT_TRUE(std::isfinite(node.position[0]));
        EXPECT_TRUE(std::isfinite(node.position[1]));
        EXPECT_TRUE(std::isfinite(node.position[2]));
    }
}

// Test: les couleurs sont dans [0, 1]
TEST(SimpleDeveloper, ColorsInValidRange) {
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createJellyfishGenome();
    std::mt19937 rng(123);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    for (const auto& node : phenotype.nodes) {
        EXPECT_GE(node.color[0], 0.0f);
        EXPECT_LE(node.color[0], 1.0f);
        EXPECT_GE(node.color[1], 0.0f);
        EXPECT_LE(node.color[1], 1.0f);
        EXPECT_GE(node.color[2], 0.0f);
        EXPECT_LE(node.color[2], 1.0f);
    }
}

// Test: les échelles sont positives
TEST(SimpleDeveloper, ScalesArePositive) {
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    for (const auto& node : phenotype.nodes) {
        EXPECT_GT(node.scale[0], 0.0f);
        EXPECT_GT(node.scale[1], 0.0f);
        EXPECT_GT(node.scale[2], 0.0f);
    }
}

// Test: les connexions ont des indices valides
TEST(SimpleDeveloper, ConnectionsHaveValidIndices) {
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    int nodeCount = static_cast<int>(phenotype.nodes.size());
    
    for (const auto& conn : phenotype.connections) {
        EXPECT_GE(conn.from, 0);
        EXPECT_LT(conn.from, nodeCount);
        EXPECT_GE(conn.to, 0);
        EXPECT_LT(conn.to, nodeCount);
    }
}

// Test: nombre de connexions = nombre de nœuds - 1 (structure d'arbre)
TEST(SimpleDeveloper, TreeStructure) {
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    // Pour un arbre, nombre de connexions = nombre de nœuds - 1
    EXPECT_EQ(phenotype.connections.size(), phenotype.nodes.size() - 1);
}

// Test: développer le même génome avec des seeds différents produit des résultats différents
TEST(SimpleDeveloper, DifferentSeedsProduceDifferentResults) {
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng1(100);
    std::mt19937 rng2(200);
    
    Phenotype p1 = dev.develop(genome, rng1);
    Phenotype p2 = dev.develop(genome, rng2);
    
    // Les deux phénotypes devraient avoir des nombres de nœuds potentiellement différents
    // ou au moins des positions différentes
    bool different = (p1.nodes.size() != p2.nodes.size());
    
    if (!different && p1.nodes.size() > 1) {
        // Vérifier si au moins une position diffère
        for (size_t i = 0; i < p1.nodes.size(); ++i) {
            if (std::abs(p1.nodes[i].position[0] - p2.nodes[i].position[0]) > 1e-6f ||
                std::abs(p1.nodes[i].position[1] - p2.nodes[i].position[1]) > 1e-6f ||
                std::abs(p1.nodes[i].position[2] - p2.nodes[i].position[2]) > 1e-6f) {
                different = true;
                break;
            }
        }
    }
    
    EXPECT_TRUE(different);
}

// Test: génome avec branching_intensity faible produit moins de nœuds
TEST(SimpleDeveloper, BranchingIntensityAffectsComplexity) {
    SimpleDeveloper dev;
    
    // Génome avec branching_intensity bas
    Genome lowBranching = GenomeFactory::createMinimalGenome();
    lowBranching.genes["branching_intensity"] = Gene(0.1f, true, 0.1f, 0.0f, 1.0f);
    lowBranching.genes["growth_bias"] = Gene(0.5f, true, 0.1f, 0.0f, 1.0f);
    
    // Génome avec branching_intensity élevé
    Genome highBranching = GenomeFactory::createMinimalGenome();
    highBranching.genes["branching_intensity"] = Gene(0.8f, true, 0.1f, 0.0f, 1.0f);
    highBranching.genes["growth_bias"] = Gene(0.5f, true, 0.1f, 0.0f, 1.0f);
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    Phenotype p1 = dev.develop(lowBranching, rng1);
    Phenotype p2 = dev.develop(highBranching, rng2);
    
    // Le phénotype avec branching_intensity élevé devrait avoir plus de nœuds
    EXPECT_LE(p1.nodes.size(), p2.nodes.size());
}
