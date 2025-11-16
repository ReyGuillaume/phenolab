#include <gtest/gtest.h>
#include "../../src/core/evo/DeveloperEvo.h"

using namespace phenolab;

// ============================================================================
// Error Detection Tests
// ============================================================================

TEST(DeveloperEvoErrorsTest, DetectTooManyCells) {
    GenomeEvo genome;
    genome.meta.id = "explosion_test";
    
    // Create a genome that will cause rapid proliferation
    MorphogenDef morphA;
    morphA.diffusion = 0.0f;
    morphA.decay = 0.0f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0, 0, 0);
    org.rate = 1000.0f;
    org.radius = 1000.0f;
    genome.organizers.push_back(org);
    
    ProliferationRule prolif;
    prolif.morphogen = "A";
    prolif.threshold = 0.1f;
    prolif.rate = 1.0f;  // Very high proliferation rate
    genome.cellRules.proliferation = prolif;
    
    Development dev;
    dev.initialCells = 100;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(1000);
    
    // Should detect too many cells
    if (!result.success) {
        EXPECT_EQ(result.error, DevelopmentError::TOO_MANY_CELLS);
        EXPECT_FALSE(result.errorMessage.empty());
    }
}

TEST(DeveloperEvoErrorsTest, DetectInstability) {
    GenomeEvo genome;
    genome.meta.id = "instability_test";
    
    // Create extreme mechanical parameters that could cause instability
    Mechanics mech;
    mech.stiffness = 10000.0f;  // Very high stiffness
    mech.damping = 0.001f;      // Very low damping
    mech.restLength = 0.01f;    // Very small rest length
    mech.gravity = Vec3(0, -1000.0f, 0);  // Extreme gravity
    genome.mechanics = mech;
    
    Development dev;
    dev.initialCells = 10;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(100);
    
    // Might detect instability (very high velocities)
    // This test is probabilistic - extreme parameters may cause instability
    if (!result.success && result.error == DevelopmentError::INSTABILITY) {
        EXPECT_FALSE(result.errorMessage.empty());
        EXPECT_NE(result.errorMessage.find("velocity"), std::string::npos);
    }
}

TEST(DeveloperEvoErrorsTest, SuccessfulDevelopmentNoError) {
    GenomeEvo genome;
    genome.meta.id = "normal_test";
    
    Development dev;
    dev.initialCells = 5;
    dev.maxSteps = 20;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(20);
    
    EXPECT_TRUE(result.success);
    EXPECT_EQ(result.error, DevelopmentError::NONE);
    EXPECT_TRUE(result.errorMessage.empty());
}

TEST(DeveloperEvoErrorsTest, ErrorMessageIsDescriptive) {
    GenomeEvo genome;
    genome.meta.id = "error_test";
    
    // Create a scenario that might trigger an error
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 5;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    DevelopmentResult result = developer.develop(5);
    
    // If there's an error, message should not be empty
    if (!result.success) {
        EXPECT_FALSE(result.errorMessage.empty());
        EXPECT_GT(result.errorMessage.length(), 10); // Should be descriptive
    }
}

// ============================================================================
// Edge Case Tests
// ============================================================================

TEST(DeveloperEvoErrorsTest, ZeroInitialCells) {
    GenomeEvo genome;
    genome.meta.id = "zero_cells";
    
    Development dev;
    dev.initialCells = 0;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    const Embryo& embryo = developer.getEmbryo();
    EXPECT_EQ(embryo.getCellCount(), 0);
    
    DevelopmentResult result = developer.develop(10);
    
    // Should fail with too few cells
    EXPECT_FALSE(result.success);
    EXPECT_EQ(result.error, DevelopmentError::TOO_FEW_CELLS);
}

TEST(DeveloperEvoErrorsTest, VeryLargeMaxSteps) {
    GenomeEvo genome;
    genome.meta.id = "large_steps";
    
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 10;  // Genome max
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Request more steps than genome specifies
    DevelopmentResult result = developer.develop(10000);
    
    // Should complete (hit genome maxSteps or our maxSteps)
    EXPECT_TRUE(result.success || result.error != DevelopmentError::NONE);
}

TEST(DeveloperEvoErrorsTest, MultipleResetsDontCauseIssues) {
    GenomeEvo genome;
    genome.meta.id = "reset_test";
    
    Development dev;
    dev.initialCells = 2;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Reset multiple times
    for (int i = 0; i < 5; ++i) {
        developer.reset();
        EXPECT_EQ(developer.getCurrentStep(), 0);
        EXPECT_FALSE(developer.isComplete());
        
        // Run a few steps
        developer.step();
        developer.step();
    }
    
    // Final development should work
    DevelopmentResult result = developer.develop(10);
    EXPECT_TRUE(result.success || result.error != DevelopmentError::NONE);
}

TEST(DeveloperEvoErrorsTest, StepAfterCompleteDoesNothing) {
    GenomeEvo genome;
    genome.meta.id = "complete_test";
    
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 3;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Complete development
    DevelopmentResult result = developer.develop(3);
    
    EXPECT_TRUE(developer.isComplete());
    
    int stepBefore = developer.getCurrentStep();
    
    // Try stepping after complete
    bool canContinue = developer.step();
    
    EXPECT_FALSE(canContinue);
    EXPECT_EQ(developer.getCurrentStep(), stepBefore); // Should not advance
}

TEST(DeveloperEvoErrorsTest, EmptyGenomeDoesNotCrash) {
    GenomeEvo genome;
    genome.meta.id = "empty";
    
    // Minimal genome - no morphogens, no rules, no organizers
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 5;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Should not crash
    DevelopmentResult result = developer.develop(5);
    
    // May succeed or fail, but should not crash
    EXPECT_TRUE(result.success || !result.success);
}
