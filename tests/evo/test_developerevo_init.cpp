#include <gtest/gtest.h>
#include "../../src/core/evo/DeveloperEvo.h"
#include "../../src/core/evo/GenomeEvoParser.h"

using namespace phenolab;

// ============================================================================
// Initialization Tests
// ============================================================================

TEST(DeveloperEvoInitTest, ConstructorFromGenome) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    DeveloperEvo developer(genome);
    
    EXPECT_EQ(developer.getCurrentStep(), 0);
    EXPECT_FALSE(developer.isComplete());
}

TEST(DeveloperEvoInitTest, InitialEmbryoCreated) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 5;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    const Embryo& embryo = developer.getEmbryo();
    EXPECT_EQ(embryo.getCellCount(), 5);
}

TEST(DeveloperEvoInitTest, InitialSnapshotRecorded) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 3;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    const auto& history = developer.getHistory();
    ASSERT_GE(history.size(), 1);
    
    EXPECT_EQ(history[0].step, 0);
    EXPECT_EQ(history[0].time, 0.0f);
    EXPECT_EQ(history[0].cellCount, 3);
}

TEST(DeveloperEvoInitTest, ResetResetsState) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 2;
    dev.maxSteps = 10;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Run a few steps
    developer.step();
    developer.step();
    
    EXPECT_GT(developer.getCurrentStep(), 0);
    
    // Reset
    developer.reset();
    
    EXPECT_EQ(developer.getCurrentStep(), 0);
    EXPECT_FALSE(developer.isComplete());
}

TEST(DeveloperEvoInitTest, LoadFromLucaGenome) {
    GenomeEvoParser parser;
    GenomeEvo genome;
    
    try {
        genome = parser.parseFile("../examples/luca.json");
    } catch (const GenomeEvoParseException& e) {
        FAIL() << "Failed to parse luca.json: " << e.what();
    }
    
    DeveloperEvo developer(genome);
    
    const Embryo& embryo = developer.getEmbryo();
    EXPECT_GT(embryo.getCellCount(), 0);
    EXPECT_EQ(developer.getCurrentStep(), 0);
}

// ============================================================================
// Step Tests
// ============================================================================

TEST(DeveloperEvoInitTest, SingleStepAdvancesSimulation) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 1;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    EXPECT_EQ(developer.getCurrentStep(), 0);
    
    bool canContinue = developer.step(1.0f);
    
    EXPECT_EQ(developer.getCurrentStep(), 1);
    // Should be able to continue (not complete yet)
    EXPECT_TRUE(canContinue || developer.isComplete());
}

TEST(DeveloperEvoInitTest, MultipleStepsIncrement) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 1;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    for (int i = 0; i < 5; ++i) {
        if (!developer.isComplete()) {
            developer.step();
        }
    }
    
    EXPECT_GE(developer.getCurrentStep(), 1);
}

TEST(DeveloperEvoInitTest, StepReturnsFalseWhenComplete) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 3;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Run until complete
    while (developer.step()) {
        // Keep stepping
    }
    
    EXPECT_TRUE(developer.isComplete());
    
    // Try to step again
    bool result = developer.step();
    EXPECT_FALSE(result);
}

// ============================================================================
// History/Logging Tests
// ============================================================================

TEST(DeveloperEvoInitTest, HistoryRecordsSnapshots) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Development dev;
    dev.initialCells = 2;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Step several times
    for (int i = 0; i < 25; ++i) {
        if (!developer.isComplete()) {
            developer.step();
        }
    }
    
    const auto& history = developer.getHistory();
    
    // Should have multiple snapshots (initial + periodic)
    EXPECT_GT(history.size(), 1);
    
    // Snapshots should be ordered by step
    for (size_t i = 1; i < history.size(); ++i) {
        EXPECT_GT(history[i].step, history[i-1].step);
    }
}

TEST(DeveloperEvoInitTest, SnapshotsCaptureState) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add a morphogen
    MorphogenDef morphA;
    morphA.diffusion = 0.1f;
    morphA.decay = 0.05f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    Development dev;
    dev.initialCells = 1;
    genome.development = dev;
    
    DeveloperEvo developer(genome);
    
    // Run a few steps
    for (int i = 0; i < 15; ++i) {
        if (!developer.isComplete()) {
            developer.step();
        }
    }
    
    const auto& history = developer.getHistory();
    
    // Check that snapshots have valid data
    for (const auto& snapshot : history) {
        EXPECT_GE(snapshot.step, 0);
        EXPECT_GE(snapshot.time, 0.0f);
        EXPECT_GT(snapshot.cellCount, 0);
        EXPECT_FALSE(snapshot.stage.empty());
    }
}
