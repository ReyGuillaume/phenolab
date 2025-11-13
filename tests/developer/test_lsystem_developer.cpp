// test_lsystem_developer.cpp - Phase 2.2 L-System Developer tests
#include <gtest/gtest.h>
#include "developer/LSystemDeveloper.h"
#include "developer/SimpleDeveloper.h"
#include "utils/GenomeFactory.h"
#include <random>
#include <cmath>

using namespace phenolab;

// Test: LSystemDeveloper produit un phénotype valide
TEST(LSystemDeveloper, ProducesValidPhenotype) {
    LSystemDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    EXPECT_GT(phenotype.nodes.size(), 0);
    EXPECT_TRUE(phenotype.isValid());
}

// Test: tous les nœuds ont des positions finies
TEST(LSystemDeveloper, AllNodesHaveFinitePositions) {
    LSystemDeveloper dev;
    Genome genome = GenomeFactory::createJellyfishGenome();
    std::mt19937 rng(123);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    for (const auto& node : phenotype.nodes) {
        EXPECT_TRUE(std::isfinite(node.position[0]));
        EXPECT_TRUE(std::isfinite(node.position[1]));
        EXPECT_TRUE(std::isfinite(node.position[2]));
    }
}

// Test: les couleurs sont dans [0, 1]
TEST(LSystemDeveloper, ColorsInValidRange) {
    LSystemDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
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
TEST(LSystemDeveloper, ScalesArePositive) {
    LSystemDeveloper dev;
    Genome genome = GenomeFactory::createJellyfishGenome();
    std::mt19937 rng(123);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    for (const auto& node : phenotype.nodes) {
        EXPECT_GT(node.scale[0], 0.0f);
        EXPECT_GT(node.scale[1], 0.0f);
        EXPECT_GT(node.scale[2], 0.0f);
    }
}

// Test: les connexions ont des indices valides
TEST(LSystemDeveloper, ConnectionsHaveValidIndices) {
    LSystemDeveloper dev;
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

// Test: génomes identiques produisent des phénotypes identiques (avec même seed)
TEST(LSystemDeveloper, IdenticalGenomesProduceIdenticalPhenotypes) {
    LSystemDeveloper dev;
    Genome genome1 = GenomeFactory::createLaminariaGenome();
    Genome genome2 = GenomeFactory::createLaminariaGenome();
    
    std::mt19937 rng1(100);
    std::mt19937 rng2(100);
    
    Phenotype p1 = dev.develop(genome1, rng1);
    Phenotype p2 = dev.develop(genome2, rng2);
    
    // Même nombre de nœuds
    EXPECT_EQ(p1.nodes.size(), p2.nodes.size());
    
    // Positions identiques (à epsilon près)
    if (p1.nodes.size() == p2.nodes.size()) {
        for (size_t i = 0; i < p1.nodes.size(); ++i) {
            EXPECT_NEAR(p1.nodes[i].position[0], p2.nodes[i].position[0], 1e-5f);
            EXPECT_NEAR(p1.nodes[i].position[1], p2.nodes[i].position[1], 1e-5f);
            EXPECT_NEAR(p1.nodes[i].position[2], p2.nodes[i].position[2], 1e-5f);
        }
    }
}

// Test: sensibilité aux mutations - petite mutation = variation locale
TEST(LSystemDeveloper, SmallMutationProducesLocalVariation) {
    LSystemDeveloper dev;
    
    // Génome de référence
    Genome genome1 = GenomeFactory::createLaminariaGenome();
    
    // Génome avec petite mutation sur un seul gène
    Genome genome2 = GenomeFactory::createLaminariaGenome();
    genome2.genes["branching_angle_mean"].value += 0.1f; // Petite variation
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    Phenotype p1 = dev.develop(genome1, rng1);
    Phenotype p2 = dev.develop(genome2, rng2);
    
    // Les phénotypes devraient avoir des tailles similaires (pas de changement radical)
    float sizeRatio = static_cast<float>(p2.nodes.size()) / static_cast<float>(p1.nodes.size());
    EXPECT_GT(sizeRatio, 0.5f);  // Pas d'effondrement
    EXPECT_LT(sizeRatio, 2.0f);  // Pas d'explosion
    
    // Vérifier que les structures ne sont pas identiques
    bool different = (p1.nodes.size() != p2.nodes.size());
    if (!different && p1.nodes.size() > 2) {
        // Au moins quelques positions doivent différer
        int diffCount = 0;
        for (size_t i = 0; i < std::min(p1.nodes.size(), p2.nodes.size()); ++i) {
            if (std::abs(p1.nodes[i].position[0] - p2.nodes[i].position[0]) > 1e-4f ||
                std::abs(p1.nodes[i].position[1] - p2.nodes[i].position[1]) > 1e-4f ||
                std::abs(p1.nodes[i].position[2] - p2.nodes[i].position[2]) > 1e-4f) {
                diffCount++;
            }
        }
        different = (diffCount > 0);
    }
    EXPECT_TRUE(different);
}

// Test: grande mutation = variation significative
TEST(LSystemDeveloper, LargeMutationProducesSignificantVariation) {
    LSystemDeveloper dev;
    
    // Génome de référence
    Genome genome1 = GenomeFactory::createLaminariaGenome();
    
    // Génome avec grande mutation
    Genome genome2 = GenomeFactory::createLaminariaGenome();
    genome2.genes["branching_intensity"].value = 0.9f; // Changement radical
    genome2.genes["growth_bias"].value = 0.2f;
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    Phenotype p1 = dev.develop(genome1, rng1);
    Phenotype p2 = dev.develop(genome2, rng2);
    
    // Les phénotypes devraient être notablement différents
    EXPECT_NE(p1.nodes.size(), p2.nodes.size());
}

// Test: comparaison avec SimpleDeveloper - deux algorithmes différents
TEST(LSystemDeveloper, DifferentFromSimpleDeveloper) {
    LSystemDeveloper lsysDev;
    SimpleDeveloper simpleDev;
    
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    Phenotype p1 = lsysDev.develop(genome, rng1);
    Phenotype p2 = simpleDev.develop(genome, rng2);
    
    // Les deux algorithmes devraient produire des résultats différents
    // (nombre de nœuds ou structure différents)
    bool different = (p1.nodes.size() != p2.nodes.size());
    
    if (!different && p1.nodes.size() > 1) {
        // Vérifier si les positions diffèrent
        for (size_t i = 0; i < std::min(size_t(5), p1.nodes.size()); ++i) {
            if (std::abs(p1.nodes[i].position[0] - p2.nodes[i].position[0]) > 1e-3f ||
                std::abs(p1.nodes[i].position[1] - p2.nodes[i].position[1]) > 1e-3f ||
                std::abs(p1.nodes[i].position[2] - p2.nodes[i].position[2]) > 1e-3f) {
                different = true;
                break;
            }
        }
    }
    
    EXPECT_TRUE(different);
}

// Test: branching_intensity influence la complexité
TEST(LSystemDeveloper, BranchingIntensityAffectsComplexity) {
    LSystemDeveloper dev;
    
    // Génome avec branching_intensity faible
    Genome lowBranching = GenomeFactory::createMinimalGenome();
    lowBranching.genes["branching_intensity"] = Gene(0.1f, true, 0.1f, 0.0f, 1.0f);
    lowBranching.genes["growth_bias"] = Gene(0.5f, true, 0.1f, 0.0f, 1.0f);
    
    // Génome avec branching_intensity élevé
    Genome highBranching = GenomeFactory::createMinimalGenome();
    highBranching.genes["branching_intensity"] = Gene(0.9f, true, 0.1f, 0.0f, 1.0f);
    highBranching.genes["growth_bias"] = Gene(0.5f, true, 0.1f, 0.0f, 1.0f);
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    Phenotype p1 = dev.develop(lowBranching, rng1);
    Phenotype p2 = dev.develop(highBranching, rng2);
    
    // Le phénotype avec branching_intensity élevé devrait avoir plus de nœuds
    EXPECT_LE(p1.nodes.size(), p2.nodes.size());
}

// Test: stabilité - pas d'explosion exponentielle
TEST(LSystemDeveloper, NoExponentialExplosion) {
    LSystemDeveloper dev;
    Genome genome = GenomeFactory::createJellyfishGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    // Limiter la complexité à un maximum raisonnable
    EXPECT_LT(phenotype.nodes.size(), 10000);
}
