// test_reproduction_strategy.cpp - Phase 3.1 Reproduction tests
#include <gtest/gtest.h>
#include "core/ReproductionStrategy.h"
#include "utils/GenomeFactory.h"
#include <random>
#include <unordered_set>

using namespace phenolab;

// Test: crossover uniforme avec seed fixe est déterministe
TEST(ReproductionStrategy, UniformCrossoverDeterministic) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::Uniform;
    params.crossoverRate = 0.5f;
    params.mutationRate = 0.0f; // Pas de mutation
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    Genome child1 = strategy.uniformCrossover(parent1, parent2, rng1);
    Genome child2 = strategy.uniformCrossover(parent1, parent2, rng2);
    
    // Les deux enfants devraient être identiques
    EXPECT_EQ(child1.genes.size(), child2.genes.size());
    
    for (const auto &pair : child1.genes) {
        ASSERT_TRUE(child2.genes.find(pair.first) != child2.genes.end());
        EXPECT_FLOAT_EQ(child1.genes[pair.first].value, child2.genes[pair.first].value);
    }
}

// Test: l'enfant hérite des gènes des deux parents
TEST(ReproductionStrategy, UniformCrossoverInheritsFromBothParents) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::Uniform;
    params.crossoverRate = 0.5f;
    params.mutationRate = 0.0f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng(42);
    Genome child = strategy.uniformCrossover(parent1, parent2, rng);
    
    // L'enfant doit avoir des gènes
    EXPECT_GT(child.genes.size(), 0);
    
    // Vérifier que certains gènes viennent de chaque parent
    int fromParent1 = 0;
    int fromParent2 = 0;
    
    for (const auto &pair : child.genes) {
        if (parent1.genes.find(pair.first) != parent1.genes.end()) {
            if (std::abs(child.genes[pair.first].value - parent1.genes.at(pair.first).value) < 1e-6f) {
                fromParent1++;
            }
        }
        if (parent2.genes.find(pair.first) != parent2.genes.end()) {
            if (std::abs(child.genes[pair.first].value - parent2.genes.at(pair.first).value) < 1e-6f) {
                fromParent2++;
            }
        }
    }
    
    // Au moins quelques gènes de chaque parent (probabiliste)
    EXPECT_GT(fromParent1, 0);
    EXPECT_GT(fromParent2, 0);
}

// Test: crossover par blocs respecte les blocs
TEST(ReproductionStrategy, BlockWiseCrossoverRespectsBlocks) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::BlockWise;
    params.mutationRate = 0.0f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng(42);
    Genome child = strategy.blockWiseCrossover(parent1, parent2, rng);
    
    // L'enfant doit avoir des blocs
    EXPECT_GT(child.geneBlocks.size(), 0);
    
    // L'enfant doit avoir des gènes
    EXPECT_GT(child.genes.size(), 0);
}

// Test: crossover single point
TEST(ReproductionStrategy, SinglePointCrossover) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::SinglePoint;
    params.mutationRate = 0.0f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng(42);
    Genome child = strategy.singlePointCrossover(parent1, parent2, rng);
    
    EXPECT_GT(child.genes.size(), 0);
}

// Test: crossover two point
TEST(ReproductionStrategy, TwoPointCrossover) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::TwoPoint;
    params.mutationRate = 0.0f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng(42);
    Genome child = strategy.twoPointCrossover(parent1, parent2, rng);
    
    EXPECT_GT(child.genes.size(), 0);
}

// Test: pipeline de reproduction complet
TEST(ReproductionStrategy, ReproducePipelineComplete) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::Uniform;
    params.crossoverRate = 0.5f;
    params.mutationRate = 0.1f;
    params.mutationAmplitude = 0.05f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng(42);
    Genome child = strategy.reproduce(parent1, parent2, rng);
    
    // L'enfant doit être valide
    EXPECT_GT(child.genes.size(), 0);
}

// Test: mutations appliquées après crossover
TEST(ReproductionStrategy, MutationAppliedAfterCrossover) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::Uniform;
    params.crossoverRate = 0.5f;
    params.mutationRate = 1.0f; // Mutation garantie
    params.mutationAmplitude = 0.2f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createLaminariaGenome(); // Parents identiques
    
    std::mt19937 rng(42);
    Genome child = strategy.reproduce(parent1, parent2, rng);
    
    // Avec parents identiques et mutation, l'enfant doit différer
    bool hasDifference = false;
    for (const auto &pair : child.genes) {
        if (parent1.genes.find(pair.first) != parent1.genes.end()) {
            if (std::abs(child.genes[pair.first].value - parent1.genes.at(pair.first).value) > 1e-5f) {
                hasDifference = true;
                break;
            }
        }
    }
    
    EXPECT_TRUE(hasDifference);
}

// Test: l'enfant respecte les contraintes min/max
TEST(ReproductionStrategy, ChildRespectsConstraints) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::Uniform;
    params.mutationRate = 0.5f;
    params.mutationAmplitude = 0.3f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng(42);
    Genome child = strategy.reproduce(parent1, parent2, rng);
    
    // Vérifier que toutes les valeurs sont dans les limites
    for (const auto &pair : child.genes) {
        const Gene &gene = pair.second;
        EXPECT_GE(gene.value, gene.minValue);
        EXPECT_LE(gene.value, gene.maxValue);
    }
}

// Test: différentes seeds produisent des enfants différents
TEST(ReproductionStrategy, DifferentSeedsProduceDifferentChildren) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::Uniform;
    params.crossoverRate = 0.5f;
    params.mutationRate = 0.1f;
    
    ReproductionStrategy strategy(params);
    
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng1(100);
    std::mt19937 rng2(200);
    
    Genome child1 = strategy.reproduce(parent1, parent2, rng1);
    Genome child2 = strategy.reproduce(parent1, parent2, rng2);
    
    // Les enfants doivent différer
    bool different = false;
    for (const auto &pair : child1.genes) {
        if (child2.genes.find(pair.first) != child2.genes.end()) {
            if (std::abs(child1.genes[pair.first].value - child2.genes[pair.first].value) > 1e-5f) {
                different = true;
                break;
            }
        }
    }
    
    EXPECT_TRUE(different);
}

// Test: modes de crossover différents produisent des résultats différents
TEST(ReproductionStrategy, DifferentCrossoverModes) {
    Genome parent1 = GenomeFactory::createLaminariaGenome();
    Genome parent2 = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    std::mt19937 rng3(42);
    std::mt19937 rng4(42);
    
    ReproductionParams params;
    params.mutationRate = 0.0f; // Pas de mutation pour isoler le crossover
    
    params.crossoverMode = CrossoverMode::Uniform;
    ReproductionStrategy uniformStrategy(params);
    Genome uniformChild = uniformStrategy.reproduce(parent1, parent2, rng1);
    
    params.crossoverMode = CrossoverMode::BlockWise;
    ReproductionStrategy blockStrategy(params);
    Genome blockChild = blockStrategy.reproduce(parent1, parent2, rng2);
    
    params.crossoverMode = CrossoverMode::SinglePoint;
    ReproductionStrategy singleStrategy(params);
    Genome singleChild = singleStrategy.reproduce(parent1, parent2, rng3);
    
    params.crossoverMode = CrossoverMode::TwoPoint;
    ReproductionStrategy twoStrategy(params);
    Genome twoChild = twoStrategy.reproduce(parent1, parent2, rng4);
    
    // Au moins deux modes doivent produire des résultats différents
    bool allSame = true;
    std::string testGene = "growth_bias";
    
    if (uniformChild.genes.find(testGene) != uniformChild.genes.end() &&
        blockChild.genes.find(testGene) != blockChild.genes.end() &&
        singleChild.genes.find(testGene) != singleChild.genes.end() &&
        twoChild.genes.find(testGene) != twoChild.genes.end()) {
        
        float v1 = uniformChild.genes[testGene].value;
        float v2 = blockChild.genes[testGene].value;
        float v3 = singleChild.genes[testGene].value;
        float v4 = twoChild.genes[testGene].value;
        
        if (std::abs(v1 - v2) > 1e-5f || std::abs(v1 - v3) > 1e-5f || 
            std::abs(v1 - v4) > 1e-5f || std::abs(v2 - v3) > 1e-5f) {
            allSame = false;
        }
    }
    
    EXPECT_FALSE(allSame);
}

// Test: paramètres configurables
TEST(ReproductionStrategy, ConfigurableParameters) {
    ReproductionParams params1;
    params1.crossoverRate = 0.3f;
    params1.mutationRate = 0.2f;
    
    ReproductionStrategy strategy;
    strategy.setParams(params1);
    
    const ReproductionParams &retrievedParams = strategy.getParams();
    EXPECT_FLOAT_EQ(retrievedParams.crossoverRate, 0.3f);
    EXPECT_FLOAT_EQ(retrievedParams.mutationRate, 0.2f);
}

// Test: reproduire avec génomes vides ne crash pas
TEST(ReproductionStrategy, EmptyGenomesDoNotCrash) {
    ReproductionStrategy strategy;
    
    Genome empty1;
    Genome empty2;
    
    std::mt19937 rng(42);
    
    EXPECT_NO_THROW({
        Genome child = strategy.reproduce(empty1, empty2, rng);
    });
}

// Test: stabilité sur plusieurs générations
TEST(ReproductionStrategy, StabilityAcrossGenerations) {
    ReproductionParams params;
    params.crossoverMode = CrossoverMode::Uniform;
    params.mutationRate = 0.05f;
    params.mutationAmplitude = 0.02f;
    
    ReproductionStrategy strategy(params);
    
    Genome gen0 = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    // Simuler plusieurs générations
    Genome current = gen0;
    for (int i = 0; i < 10; ++i) {
        Genome partner = GenomeFactory::createJellyfishGenome();
        current = strategy.reproduce(current, partner, rng);
        
        // Vérifier la validité à chaque génération
        EXPECT_GT(current.genes.size(), 0);
    }
}
