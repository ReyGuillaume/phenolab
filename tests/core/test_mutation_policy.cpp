// test_mutation_policy.cpp - Phase 3.2 Mutation policy tests
#include <gtest/gtest.h>
#include "core/MutationPolicy.h"
#include "utils/GenomeFactory.h"
#include <random>

using namespace phenolab;

// Test: mutation locale affecte des gènes individuels
TEST(MutationPolicy, LocalMutationAffectsIndividualGenes) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseRate = 1.0f; // Garantir mutations
    params.baseAmplitude = 0.1f;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    Genome original = genome;
    
    std::mt19937 rng(42);
    MutationStats stats = policy.applyMutation(genome, rng);
    
    // Au moins quelques gènes ont changé
    EXPECT_GT(stats.genesChanged, 0);
    EXPECT_GT(stats.meanChange, 0.0f);
}

// Test: mutation par blocs affecte des groupes de gènes
TEST(MutationPolicy, BlockMutationAffectsGroups) {
    MutationParams params;
    params.policyType = MutationPolicyType::Block;
    params.baseRate = 1.0f;
    params.baseAmplitude = 0.1f;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    
    std::mt19937 rng(42);
    MutationStats stats = policy.applyMutation(genome, rng);
    
    EXPECT_GE(stats.genesChanged, 0);
    EXPECT_EQ(stats.totalGenes, static_cast<int>(genome.genes.size()));
}

// Test: mutation globale applique une amplitude commune
TEST(MutationPolicy, GlobalMutationUsesCommonAmplitude) {
    MutationParams params;
    params.policyType = MutationPolicyType::Global;
    params.baseRate = 1.0f;
    params.baseAmplitude = 0.1f;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    
    std::mt19937 rng(42);
    MutationStats stats = policy.applyMutation(genome, rng);
    
    EXPECT_GT(stats.genesChanged, 0);
}

// Test: adaptation progressive réduit l'amplitude
TEST(MutationPolicy, AdaptiveAmplitudeDecreases) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseAmplitude = 0.1f;
    params.adaptiveDecay = 0.9f;
    params.minAmplitude = 0.01f;
    params.useAdaptive = true;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    
    float initialAmplitude = policy.getCurrentAmplitude();
    
    std::mt19937 rng(42);
    for (int i = 0; i < 5; ++i) {
        policy.applyMutation(genome, rng);
    }
    
    float finalAmplitude = policy.getCurrentAmplitude();
    
    EXPECT_LT(finalAmplitude, initialAmplitude);
    EXPECT_GE(finalAmplitude, params.minAmplitude);
}

// Test: amplitude ne descend pas sous le minimum
TEST(MutationPolicy, AmplitudeRespectsMinimum) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseAmplitude = 0.05f;
    params.adaptiveDecay = 0.5f;
    params.minAmplitude = 0.01f;
    params.useAdaptive = true;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    
    std::mt19937 rng(42);
    // Appliquer beaucoup de mutations
    for (int i = 0; i < 100; ++i) {
        policy.applyMutation(genome, rng);
    }
    
    EXPECT_GE(policy.getCurrentAmplitude(), params.minAmplitude);
}

// Test: resetAmplitude restaure la valeur de base
TEST(MutationPolicy, ResetAmplitudeRestoresBase) {
    MutationParams params;
    params.baseAmplitude = 0.1f;
    params.adaptiveDecay = 0.9f;
    params.useAdaptive = true;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    
    std::mt19937 rng(42);
    for (int i = 0; i < 5; ++i) {
        policy.applyMutation(genome, rng);
    }
    
    policy.resetAmplitude();
    
    EXPECT_FLOAT_EQ(policy.getCurrentAmplitude(), params.baseAmplitude);
}

// Test: statistiques de mutation sont cohérentes
TEST(MutationPolicy, MutationStatsAreConsistent) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseRate = 0.5f;
    params.baseAmplitude = 0.1f;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    
    std::mt19937 rng(42);
    MutationStats stats = policy.applyMutation(genome, rng);
    
    // Vérifier cohérence
    EXPECT_LE(stats.genesChanged, stats.totalGenes);
    EXPECT_GE(stats.meanChange, 0.0f);
    EXPECT_GE(stats.variance, 0.0f);
    EXPECT_GE(stats.maxChange, stats.meanChange);
    
    float ratio = stats.getMutationRatio();
    EXPECT_GE(ratio, 0.0f);
    EXPECT_LE(ratio, 1.0f);
}

// Test: distance génomique entre génomes identiques est 0
TEST(MutationPolicy, GenomicDistanceIdenticalIsZero) {
    Genome genome1 = GenomeFactory::createLaminariaGenome();
    Genome genome2 = GenomeFactory::createLaminariaGenome();
    
    float distance = MutationPolicy::genomicDistance(genome1, genome2);
    
    EXPECT_FLOAT_EQ(distance, 0.0f);
}

// Test: distance génomique entre génomes différents est positive
TEST(MutationPolicy, GenomicDistanceDifferentIsPositive) {
    Genome genome1 = GenomeFactory::createLaminariaGenome();
    Genome genome2 = GenomeFactory::createJellyfishGenome();
    
    float distance = MutationPolicy::genomicDistance(genome1, genome2);
    
    EXPECT_GT(distance, 0.0f);
}

// Test: distance augmente avec les mutations
TEST(MutationPolicy, DistanceIncreasesWithMutations) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseRate = 1.0f;
    params.baseAmplitude = 0.2f;
    
    MutationPolicy policy(params);
    
    Genome original = GenomeFactory::createLaminariaGenome();
    Genome mutated = original;
    
    std::mt19937 rng(42);
    policy.applyMutation(mutated, rng);
    
    float distance = MutationPolicy::genomicDistance(original, mutated);
    
    EXPECT_GT(distance, 0.0f);
}

// Test: stabilité sur générations successives
TEST(MutationPolicy, StabilityMeasurement) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseRate = 0.1f;
    params.baseAmplitude = 0.02f;
    
    MutationPolicy policy(params);
    
    std::vector<Genome> generations;
    generations.push_back(GenomeFactory::createLaminariaGenome());
    
    std::mt19937 rng(42);
    for (int i = 0; i < 10; ++i) {
        Genome next = generations.back();
        policy.applyMutation(next, rng);
        generations.push_back(next);
    }
    
    float stability = MutationPolicy::measureStability(generations);
    
    EXPECT_GT(stability, 0.0f);
    EXPECT_LE(stability, 1.0f);
}

// Test: haute amplitude = moins de stabilité
TEST(MutationPolicy, HighAmplitudeReducesStability) {
    // Configuration avec faible amplitude
    MutationParams lowParams;
    lowParams.policyType = MutationPolicyType::Local;
    lowParams.baseRate = 0.2f;
    lowParams.baseAmplitude = 0.01f;
    
    MutationPolicy lowPolicy(lowParams);
    
    std::vector<Genome> lowGenerations;
    lowGenerations.push_back(GenomeFactory::createLaminariaGenome());
    
    std::mt19937 rng1(42);
    for (int i = 0; i < 10; ++i) {
        Genome next = lowGenerations.back();
        lowPolicy.applyMutation(next, rng1);
        lowGenerations.push_back(next);
    }
    
    // Configuration avec haute amplitude
    MutationParams highParams;
    highParams.policyType = MutationPolicyType::Local;
    highParams.baseRate = 0.2f;
    highParams.baseAmplitude = 0.2f;
    
    MutationPolicy highPolicy(highParams);
    
    std::vector<Genome> highGenerations;
    highGenerations.push_back(GenomeFactory::createLaminariaGenome());
    
    std::mt19937 rng2(42);
    for (int i = 0; i < 10; ++i) {
        Genome next = highGenerations.back();
        highPolicy.applyMutation(next, rng2);
        highGenerations.push_back(next);
    }
    
    float lowStability = MutationPolicy::measureStability(lowGenerations);
    float highStability = MutationPolicy::measureStability(highGenerations);
    
    // Plus faible amplitude devrait donner plus de stabilité
    EXPECT_GT(lowStability, highStability);
}

// Test: variance augmente avec l'amplitude
TEST(MutationPolicy, VarianceIncreasesWithAmplitude) {
    Genome genome1 = GenomeFactory::createLaminariaGenome();
    Genome genome2 = GenomeFactory::createLaminariaGenome();
    
    MutationParams lowParams;
    lowParams.baseAmplitude = 0.02f;
    lowParams.baseRate = 1.0f;
    
    MutationParams highParams;
    highParams.baseAmplitude = 0.2f;
    highParams.baseRate = 1.0f;
    
    MutationPolicy lowPolicy(lowParams);
    MutationPolicy highPolicy(highParams);
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    MutationStats lowStats = lowPolicy.applyMutation(genome1, rng1);
    MutationStats highStats = highPolicy.applyMutation(genome2, rng2);
    
    // Plus haute amplitude devrait donner plus de variance
    EXPECT_LT(lowStats.variance, highStats.variance);
}

// Test: politiques différentes produisent statistiques différentes
TEST(MutationPolicy, DifferentPoliciesProduceDifferentStats) {
    Genome genome1 = GenomeFactory::createLaminariaGenome();
    Genome genome2 = genome1;
    Genome genome3 = genome1;
    
    MutationParams params;
    params.baseRate = 0.5f;
    params.baseAmplitude = 0.1f;
    
    params.policyType = MutationPolicyType::Local;
    MutationPolicy localPolicy(params);
    
    params.policyType = MutationPolicyType::Block;
    MutationPolicy blockPolicy(params);
    
    params.policyType = MutationPolicyType::Global;
    MutationPolicy globalPolicy(params);
    
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    std::mt19937 rng3(42);
    
    MutationStats localStats = localPolicy.applyMutation(genome1, rng1);
    MutationStats blockStats = blockPolicy.applyMutation(genome2, rng2);
    MutationStats globalStats = globalPolicy.applyMutation(genome3, rng3);
    
    // Au moins deux politiques devraient produire des résultats différents
    bool different = (localStats.genesChanged != blockStats.genesChanged) ||
                     (localStats.genesChanged != globalStats.genesChanged) ||
                     (blockStats.genesChanged != globalStats.genesChanged);
    
    EXPECT_TRUE(different);
}

// Test: N générations successives avec paramètres constants
TEST(MutationPolicy, ConsistentMutationsOverGenerations) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseRate = 0.1f;
    params.baseAmplitude = 0.05f;
    params.useAdaptive = false;
    
    MutationPolicy policy(params);
    
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    std::vector<float> distances;
    Genome previous = genome;
    
    for (int i = 0; i < 20; ++i) {
        Genome next = previous;
        policy.applyMutation(next, rng);
        
        float dist = MutationPolicy::genomicDistance(previous, next);
        distances.push_back(dist);
        
        previous = next;
    }
    
    // Les distances devraient être relativement constantes
    float meanDist = 0.0f;
    for (float d : distances) {
        meanDist += d;
    }
    meanDist /= distances.size();
    
    // Vérifier que la majorité des distances restent dans une plage raisonnable
    int withinRange = 0;
    for (float d : distances) {
        if (std::abs(d - meanDist) < meanDist * 3.0f) {
            withinRange++;
        }
    }
    EXPECT_GT(withinRange, static_cast<int>(distances.size() * 0.8f));
}

// Test: adaptation progressive converge
TEST(MutationPolicy, AdaptiveMutationConverges) {
    MutationParams params;
    params.policyType = MutationPolicyType::Local;
    params.baseAmplitude = 0.2f;
    params.adaptiveDecay = 0.95f;
    params.minAmplitude = 0.01f;
    params.useAdaptive = true;
    
    MutationPolicy policy(params);
    Genome genome = GenomeFactory::createLaminariaGenome();
    
    std::mt19937 rng(42);
    
    std::vector<float> amplitudes;
    for (int i = 0; i < 100; ++i) {
        policy.applyMutation(genome, rng);
        amplitudes.push_back(policy.getCurrentAmplitude());
    }
    
    // L'amplitude devrait converger vers la valeur minimale
    EXPECT_NEAR(amplitudes.back(), params.minAmplitude, 0.002f);
}
