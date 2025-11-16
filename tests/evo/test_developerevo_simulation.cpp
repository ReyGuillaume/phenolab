#include <gtest/gtest.h>
#include "../../src/core/evo/DeveloperEvo.h"
#include "../../src/core/evo/GenomeEvoParser.h"

using namespace phenolab;

// ============================================================================
// Complete Development Tests
// ============================================================================

TEST(DeveloperEvoSimulationTest, DevelopSimpleOrganism) {
    GenomeEvo genome;
    genome.meta.id = "simple";
    
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 50;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(50);
    
    EXPECT_TRUE(result.success) << result.errorMessage;
    EXPECT_EQ(result.error, DevelopmentError::NONE);
    EXPECT_GT(result.finalCellCount, 0);
}

TEST(DeveloperEvoSimulationTest, DevelopReturnsValidPhenotype) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 3;
    dev.maxSteps = 20;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(20);
    
    ASSERT_TRUE(result.success);
    
    // Phenotype should have vertices
    EXPECT_GT(result.phenotype.vertices().size(), 0);
    EXPECT_EQ(result.phenotype.vertices().size(), result.phenotype.colors().size());
}

TEST(DeveloperEvoSimulationTest, DevelopWithProliferation) {
    GenomeEvo genome;
    genome.meta.id = "proliferation_test";
    
    // Add morphogen
    MorphogenDef morphA;
    morphA.diffusion = 0.1f;
    morphA.decay = 0.01f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    // Add organizer to produce morphogen
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0, 0, 0);
    org.rate = 5.0f;
    org.radius = 10.0f;
    genome.organizers.push_back(org);
    
    // Add proliferation rule
    ProliferationRule prolif;
    prolif.morphogen = "A";
    prolif.threshold = 0.5f;
    prolif.rate = 0.5f;
    genome.cellRules.proliferation = prolif;
    
    Development dev;
    dev.initialCells = 1;
    dev.initialPosition = Vec3(0, 0, 0);
    dev.maxSteps = 30;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(30);
    
    ASSERT_TRUE(result.success) << result.errorMessage;
    
    // Should have grown (more cells than initial)
    EXPECT_GT(result.finalCellCount, 1);
}

TEST(DeveloperEvoSimulationTest, DevelopWithDifferentiation) {
    GenomeEvo genome;
    genome.meta.id = "differentiation_test";
    
    // Add morphogen
    MorphogenDef morphB;
    morphB.diffusion = 0.2f;
    morphB.decay = 0.02f;
    morphB.production = 1.0f;
    genome.morphogens["B"] = morphB;
    
    // Add organizer
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "B";
    org.pos = Vec3(0, 0, 0);
    org.rate = 3.0f;
    org.radius = 5.0f;
    genome.organizers.push_back(org);
    
    // Add differentiation rule
    DifferentiationRule diff;
    diff.morphogen = "B";
    diff.min = 1.0f;
    diff.max = 10.0f;
    diff.target = "specialized_cell";
    genome.cellRules.differentiation.push_back(diff);
    
    Development dev;
    dev.initialCells = 2;
    dev.initialPosition = Vec3(0, 0, 0);
    dev.maxSteps = 20;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(20);
    
    ASSERT_TRUE(result.success) << result.errorMessage;
    EXPECT_GT(result.finalCellCount, 0);
}

TEST(DeveloperEvoSimulationTest, DevelopLucaGenome) {
    GenomeEvoParser parser;
    GenomeEvo genome;
    
    try {
        genome = parser.parseFile("../examples/luca.json");
    } catch (const GenomeEvoParseException& e) {
        FAIL() << "Failed to parse luca.json: " << e.what();
    }
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(100);
    
    EXPECT_TRUE(result.success) << result.errorMessage;
    EXPECT_GT(result.finalCellCount, 0);
    EXPECT_GT(result.phenotype.vertices().size(), 0);
}

TEST(DeveloperEvoSimulationTest, ResultContainsHistory) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 25;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(25);
    
    ASSERT_TRUE(result.success);
    
    // Should have recorded history
    EXPECT_GT(result.history.size(), 0);
    
    // Final stats should match last snapshot
    if (!result.history.empty()) {
        const auto& lastSnapshot = result.history.back();
        EXPECT_EQ(result.finalStep, lastSnapshot.step);
        EXPECT_EQ(result.finalCellCount, lastSnapshot.cellCount);
    }
}

TEST(DeveloperEvoSimulationTest, MaxStepsEndsSimulation) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 1;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    int maxSteps = 15;
    DevelopmentResult result = developer.develop(maxSteps);
    
    // Should complete successfully even if not naturally complete
    EXPECT_TRUE(result.success);
    EXPECT_LE(result.finalStep, maxSteps);
}

TEST(DeveloperEvoSimulationTest, PhenotypeColorsBasedOnCellType) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 5;
    dev.maxSteps = 10;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(10);
    
    ASSERT_TRUE(result.success);
    
    // Each vertex should have a corresponding color
    EXPECT_EQ(result.phenotype.vertices().size(), result.phenotype.colors().size());
    
    // Colors should be valid (0-1 range)
    for (const auto& color : result.phenotype.colors()) {
        EXPECT_GE(color.r, 0.0f);
        EXPECT_LE(color.r, 1.0f);
        EXPECT_GE(color.g, 0.0f);
        EXPECT_LE(color.g, 1.0f);
        EXPECT_GE(color.b, 0.0f);
        EXPECT_LE(color.b, 1.0f);
    }
}

// ============================================================================
// Custom deltaTime Tests
// ============================================================================

TEST(DeveloperEvoSimulationTest, CustomDeltaTime) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 1;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    float deltaTime = 0.5f;
    int maxSteps = 10;
    
    DevelopmentResult result = developer.develop(maxSteps, deltaTime);
    
    EXPECT_TRUE(result.success);
    
    // Final time should be approximately steps * deltaTime
    float expectedTime = result.finalStep * deltaTime;
    EXPECT_NEAR(result.finalTime, expectedTime, 0.01f);
}
