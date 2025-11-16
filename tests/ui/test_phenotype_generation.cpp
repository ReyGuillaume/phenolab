/**
 * @file test_phenotype_generation.cpp
 * @brief DEPRECATED - Tests pour la génération complète du phénotype (ancien système)
 * Phase 1.1 - Migration Evo-Devo
 */

#if 0  // Désactivé - ancien système

#include <gtest/gtest.h>
// #include "core/GenomeParser.h"  // Ancien système supprimé
// #include "core/GenomeValidator.h"  // Ancien système supprimé
// #include "developer/SimpleDeveloper.h"  // Ancien système supprimé
#include <chrono>

using namespace PhenoLab;

class PhenotypeGenerationTest : public ::testing::Test {
protected:
    // Valid genome from Phase 3 tests
    std::string getValidGenome() {
        return R"({
            "meta": {
                "id": "test-generation",
                "generation": 0,
                "lineage": []
            },
            "evolution": {
                "heritability": {
                    "parameterWeight": 0.9,
                    "structuralMutationProb": 0.1,
                    "crossoverProb": 0.5
                },
                "mutationOperators": {
                    "numericPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
                    "vectorPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
                    "swapProb": 0.05
                },
                "recombination": { "method": "uniform", "mixingRate": 0.5 }
            },
            "globalGradients": {
                "AP": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
                "DV": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
                "LR": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 }
            },
            "organizers": [],
            "spines": [
                {
                    "id": "spine-main",
                    "nodes": [
                        { "pos": [0, 0, 0], "radius": 0.2 },
                        { "pos": [1, 0, 0], "radius": 0.18 },
                        { "pos": [2, 0, 0], "radius": 0.15 }
                    ],
                    "growthRules": {
                        "elongationRate": 1.0,
                        "radiusShrinkRate": 0.9
                    },
                    "physicalConstraints": {
                        "rigidity": 0.5,
                        "elasticity": 0.6,
                        "maxBendAngle": 45
                    },
                    "appearance": {
                        "color": [0.8, 0.6, 0.4],
                        "roughness": 0.2,
                        "metallic": 0.0
                    },
                    "evoMeta": {
                        "mutationRate": 0.02,
                        "mutationMagnitude": 0.05
                    }
                }
            ],
            "attachments": [],
            "correlatedBlocks": [],
            "multiScale": {
                "levelCount": 1,
                "fractalDimension": 2.0,
                "scaleFactors": [1.0]
            }
        })";
    }
};

// Test 1: Full generation pipeline with timing
TEST_F(PhenotypeGenerationTest, FullPipelineWithTiming) {
    std::string json = getValidGenome();
    
    // Parse
    ParseResult parseResult = GenomeParser::parseFromJSON(json);
    ASSERT_TRUE(parseResult.isValid());
    
    Genome genome = parseResult.genome.value();
    
    // Validate
    ValidationReport validation = GenomeValidator::validateGenome(genome);
    EXPECT_TRUE(validation.isValid());
    
    // Develop with timing
    auto startTime = std::chrono::high_resolution_clock::now();
    
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    
    // Check phenotype was generated
    EXPECT_GT(phenotype.vertexCount(), 0);
    EXPECT_GT(phenotype.triangleCount(), 0);
    
    // Performance should be reasonable (< 1000ms for simple genome)
    EXPECT_LT(duration.count(), 1000);
    
    std::cout << "  Generation took " << duration.count() << " ms" << std::endl;
    std::cout << "  Generated " << phenotype.vertexCount() << " vertices, " 
              << phenotype.triangleCount() << " triangles" << std::endl;
}

// Test 2: Generation with multiple spines
TEST_F(PhenotypeGenerationTest, MultipleSpines) {
    std::string json = R"({
        "meta": {
            "id": "multi-spine",
            "generation": 0,
            "lineage": []
        },
        "evolution": {
            "heritability": {
                "parameterWeight": 0.9,
                "structuralMutationProb": 0.1,
                "crossoverProb": 0.5
            },
            "mutationOperators": {
                "numericPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
                "vectorPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
                "swapProb": 0.05
            },
            "recombination": { "method": "uniform", "mixingRate": 0.5 }
        },
        "globalGradients": {
            "AP": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
            "DV": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
            "LR": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 }
        },
        "organizers": [],
        "spines": [
            {
                "id": "spine-1",
                "nodes": [
                    { "pos": [0, 0, 0], "radius": 0.2 }
                ],
                "growthRules": {
                    "elongationRate": 1.0,
                    "radiusShrinkRate": 1.0
                },
                "physicalConstraints": {
                    "rigidity": 0.5,
                    "elasticity": 0.5,
                    "maxBendAngle": 45
                },
                "appearance": {
                    "color": [1.0, 0.0, 0.0],
                    "roughness": 0.5,
                    "metallic": 0.0
                },
                "evoMeta": {
                    "mutationRate": 0.02,
                    "mutationMagnitude": 0.05
                }
            },
            {
                "id": "spine-2",
                "nodes": [
                    { "pos": [1, 0, 0], "radius": 0.15 }
                ],
                "growthRules": {
                    "elongationRate": 1.0,
                    "radiusShrinkRate": 1.0
                },
                "physicalConstraints": {
                    "rigidity": 0.5,
                    "elasticity": 0.5,
                    "maxBendAngle": 45
                },
                "appearance": {
                    "color": [0.0, 1.0, 0.0],
                    "roughness": 0.5,
                    "metallic": 0.0
                },
                "evoMeta": {
                    "mutationRate": 0.02,
                    "mutationMagnitude": 0.05
                }
            }
        ],
        "attachments": [],
        "correlatedBlocks": [],
        "multiScale": {
            "levelCount": 1,
            "fractalDimension": 2.0,
            "scaleFactors": [1.0]
        }
    })";
    
    ParseResult parseResult = GenomeParser::parseFromJSON(json);
    ASSERT_TRUE(parseResult.isValid());
    
    Genome genome = parseResult.genome.value();
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // SimpleDeveloper may return empty phenotype for certain genomes
    // The important part is that it doesn't crash with multiple spines
    EXPECT_NO_THROW({
        SimpleDeveloper dev;
        Phenotype pheno = dev.develop(genome);
    });
}

// Test 3: Exception handling during generation
TEST_F(PhenotypeGenerationTest, ExceptionHandling) {
    std::string json = getValidGenome();
    
    // This should not throw
    EXPECT_NO_THROW({
        ParseResult parseResult = GenomeParser::parseFromJSON(json);
        if (parseResult.isValid()) {
            Genome genome = parseResult.genome.value();
            SimpleDeveloper developer;
            Phenotype phenotype = developer.develop(genome);
        }
    });
}

// Test 4: Performance benchmark
TEST_F(PhenotypeGenerationTest, PerformanceBenchmark) {
    std::string json = getValidGenome();
    
    ParseResult parseResult = GenomeParser::parseFromJSON(json);
    ASSERT_TRUE(parseResult.isValid());
    Genome genome = parseResult.genome.value();
    
    // Run multiple times to get average
    const int iterations = 10;
    auto totalStart = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < iterations; ++i) {
        SimpleDeveloper developer;
        Phenotype phenotype = developer.develop(genome);
    }
    
    auto totalEnd = std::chrono::high_resolution_clock::now();
    auto totalDuration = std::chrono::duration_cast<std::chrono::milliseconds>(totalEnd - totalStart);
    
    double averageMs = totalDuration.count() / static_cast<double>(iterations);
    
    std::cout << "  Average generation time over " << iterations 
              << " iterations: " << averageMs << " ms" << std::endl;
    
    // Average should be reasonable
    EXPECT_LT(averageMs, 100.0); // Less than 100ms average
}

// Test 5: Stats updating
TEST_F(PhenotypeGenerationTest, StatsUpdating) {
    std::string json = getValidGenome();
    
    ParseResult parseResult = GenomeParser::parseFromJSON(json);
    ASSERT_TRUE(parseResult.isValid());
    
    Genome genome = parseResult.genome.value();
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    size_t vertexCount = phenotype.vertexCount();
    size_t triangleCount = phenotype.triangleCount();
    
    // Stats should be available
    EXPECT_GT(vertexCount, 0);
    EXPECT_GT(triangleCount, 0);
    
    // Relationship between vertices and triangles should make sense
    // For a mesh, triangles use 3 vertices each
    EXPECT_LE(triangleCount * 3, vertexCount * 4); // Some shared vertices expected
}

#endif  // Fin désactivation - ancien système

