#include <gtest/gtest.h>
#include "../../src/core/evo/Embryo.h"
#include "../../src/core/evo/GenomeEvoParser.h"

using namespace phenolab;

// ============================================================================
// Basic Initialization Tests
// ============================================================================

TEST(EmbryoInitTest, DefaultConstructor) {
    Embryo embryo;
    
    EXPECT_EQ(embryo.getCurrentStep(), 0);
    EXPECT_EQ(embryo.getCurrentTime(), 0.0f);
    EXPECT_FALSE(embryo.isComplete());
    EXPECT_FALSE(embryo.isPaused());
}

TEST(EmbryoInitTest, InitializeFromGenome) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add one morphogen
    MorphogenDef morphA;
    morphA.diffusion = 0.5f;
    morphA.decay = 0.1f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    // Set default development params
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 1; genome.development = dev;
    
    Embryo embryo(genome);
    
    EXPECT_EQ(embryo.getCellCount(), 1);
    EXPECT_NE(embryo.getMorphogen("A"), nullptr);
    EXPECT_EQ(embryo.getCurrentStep(), 0);
    EXPECT_EQ(embryo.getCurrentStage(), "active");
}

TEST(EmbryoInitTest, InitializeWithMultipleCells) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 5; genome.development = dev;
    
    Embryo embryo(genome);
    
    EXPECT_EQ(embryo.getCellCount(), 5);
}

TEST(EmbryoInitTest, InitializeWithDifferentiatedType) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 1; genome.development = dev;
    Development dev; if (genome.development) dev = *genome.development; dev.initialType = "fin_cell"; genome.development = dev;
    
    Embryo embryo(genome);
    
    ASSERT_EQ(embryo.getCellCount(), 1);
    auto cells = embryo.getCells();
    EXPECT_EQ(cells[0]->getTypeString(), "fin_cell");
}

TEST(EmbryoInitTest, InitializeWithPosition) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 1; genome.development = dev;
    Development dev; if (genome.development) dev = *genome.development; dev.initialPosition = Vec3(1.0f, 2.0f, 3.0f); genome.development = dev;
    
    Embryo embryo(genome);
    
    ASSERT_EQ(embryo.getCellCount(), 1);
    auto cells = embryo.getCells();
    Vec3 pos = cells[0]->getPosition();
    
    EXPECT_FLOAT_EQ(pos.x, 1.0f);
    EXPECT_FLOAT_EQ(pos.y, 2.0f);
    EXPECT_FLOAT_EQ(pos.z, 3.0f);
}

// ============================================================================
// Morphogen Initialization Tests
// ============================================================================

TEST(EmbryoInitTest, MorphogensCreated) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    MorphogenDef morphA;
    morphA.diffusion = 0.5f;
    morphA.decay = 0.1f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    MorphogenDef morphB;
    morphB.diffusion = 0.3f;
    morphB.decay = 0.2f;
    morphB.production = 0.8f;
    genome.morphogens["B"] = morphB;
    
    Embryo embryo(genome);
    
    EXPECT_NE(embryo.getMorphogen("A"), nullptr);
    EXPECT_NE(embryo.getMorphogen("B"), nullptr);
    EXPECT_EQ(embryo.getMorphogen("C"), nullptr);
    
    EXPECT_EQ(embryo.getMorphogen("A")->getDiffusion(), 0.5f);
    EXPECT_EQ(embryo.getMorphogen("B")->getDecay(), 0.2f);
}

// ============================================================================
// Load from File Tests
// ============================================================================

TEST(EmbryoInitTest, InitializeFromLucaFile) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    Embryo embryo(genome);
    
    // Check basic state
    EXPECT_GT(embryo.getCellCount(), 0);
    EXPECT_EQ(embryo.getCurrentStep(), 0);
    EXPECT_EQ(embryo.getCurrentStage(), "active");
    
    // Check morphogens
    EXPECT_NE(embryo.getMorphogen("A"), nullptr);
    EXPECT_NE(embryo.getMorphogen("B"), nullptr);
    EXPECT_NE(embryo.getMorphogen("C"), nullptr);
}

TEST(EmbryoInitTest, LucaHasOrganizers) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    // Luca should have 4 organizers
    EXPECT_EQ(genome.organizers.size(), 4);
    
    Embryo embryo(genome);
    
    // Embryo should be ready to simulate
    EXPECT_FALSE(embryo.isComplete());
    EXPECT_FALSE(embryo.isPaused());
}

TEST(EmbryoInitTest, LucaHasCellRules) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    // Check proliferation rule exists
    EXPECT_TRUE(genome.cellRules.proliferation.has_value());
    
    // Check differentiation rules
    EXPECT_GT(genome.cellRules.differentiation.size(), 0);
    
    Embryo embryo(genome);
    EXPECT_GT(embryo.getCellCount(), 0);
}

// ============================================================================
// Reset Tests
// ============================================================================

TEST(EmbryoInitTest, Reset) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 3; genome.development = dev;
    
    Embryo embryo(genome);
    
    // Simulate a few steps
    embryo.step();
    embryo.step();
    EXPECT_GT(embryo.getCurrentStep(), 0);
    
    // Reset
    embryo.reset();
    
    EXPECT_EQ(embryo.getCurrentStep(), 0);
    EXPECT_EQ(embryo.getCurrentTime(), 0.0f);
    EXPECT_FALSE(embryo.isComplete());
    EXPECT_EQ(embryo.getCellCount(), 3);
}

// ============================================================================
// Pause/Resume Tests
// ============================================================================

TEST(EmbryoInitTest, PauseResume) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    EXPECT_FALSE(embryo.isPaused());
    
    embryo.pause();
    EXPECT_TRUE(embryo.isPaused());
    
    // Step should not advance when paused
    int stepBefore = embryo.getCurrentStep();
    embryo.step();
    EXPECT_EQ(embryo.getCurrentStep(), stepBefore);
    
    embryo.resume();
    EXPECT_FALSE(embryo.isPaused());
    
    // Step should now advance
    embryo.step();
    EXPECT_GT(embryo.getCurrentStep(), stepBefore);
}

// ============================================================================
// Cell Management Tests
// ============================================================================

TEST(EmbryoInitTest, AddCell) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    int initialCount = embryo.getCellCount();
    
    auto newCell = std::make_shared<Cell>(Vec3(1, 2, 3), "stem");
    embryo.addCell(newCell);
    
    EXPECT_EQ(embryo.getCellCount(), initialCount + 1);
}

TEST(EmbryoInitTest, RemoveCell) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 3; genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    ASSERT_GT(cells.size(), 0);
    
    int cellIdToRemove = cells[0]->getId();
    embryo.removeCell(cellIdToRemove);
    
    EXPECT_EQ(embryo.getCellCount(), 2);
}

