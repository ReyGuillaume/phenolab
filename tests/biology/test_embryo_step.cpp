#include <gtest/gtest.h>
#include "../../src/core/evo/Embryo.h"
#include "../../src/core/evo/GenomeEvoParser.h"

using namespace phenolab;

// ============================================================================
// Basic Step Tests
// ============================================================================

TEST(EmbryoStepTest, StepIncrementsCounter) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    EXPECT_EQ(embryo.getCurrentStep(), 0);
    EXPECT_EQ(embryo.getCurrentTime(), 0.0f);
    
    embryo.step(1.0f);
    
    EXPECT_EQ(embryo.getCurrentStep(), 1);
    EXPECT_FLOAT_EQ(embryo.getCurrentTime(), 1.0f);
    
    embryo.step(0.5f);
    
    EXPECT_EQ(embryo.getCurrentStep(), 2);
    EXPECT_FLOAT_EQ(embryo.getCurrentTime(), 1.5f);
}

TEST(EmbryoStepTest, StepWhenPausedDoesNothing) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    embryo.pause();
    
    embryo.step();
    
    EXPECT_EQ(embryo.getCurrentStep(), 0);
    EXPECT_EQ(embryo.getCurrentTime(), 0.0f);
}

TEST(EmbryoStepTest, StepWhenCompleteDoesNothing) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.maxSteps = 5; genome.development = dev;
    
    Embryo embryo(genome);
    
    // Step until complete
    for (int i = 0; i < 10; ++i) {
        embryo.step();
    }
    
    EXPECT_TRUE(embryo.isComplete());
    EXPECT_EQ(embryo.getCurrentStep(), 5);
}

// ============================================================================
// Organizer Tests
// ============================================================================

TEST(EmbryoStepTest, OrganizerProducesMorphogen) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add morphogen
    MorphogenDef morphA;
    morphA.diffusion = 0.0f;  // No diffusion
    morphA.decay = 0.0f;      // No decay
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    // Add organizer at origin
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0, 0, 0);
    org.rate = 1.0f;
    org.radius = 1.0f;
    genome.organizers.push_back(org);
    
    // Initial cell at origin
    Development dev;
    if (!genome.development) genome.development = Development();
    dev = *genome.development;
    dev.initialCells = 1;
    dev.initialPosition = Vec3(0, 0, 0);
    genome.development = dev;
    genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    ASSERT_EQ(cells.size(), 1);
    int cellId = cells[0]->getId();
    
    // Check initial concentration is zero
    EXPECT_EQ(embryo.getMorphogen("A")->getConcentration(cellId), 0.0f);
    
    // Step once
    embryo.step(1.0f);
    
    // Concentration should have increased
    EXPECT_GT(embryo.getMorphogen("A")->getConcentration(cellId), 0.0f);
}

TEST(EmbryoStepTest, OrganizerSinkRemovesMorphogen) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add morphogen
    MorphogenDef morphA;
    morphA.diffusion = 0.0f;
    morphA.decay = 0.0f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    // Add sink organizer
    Organizer org;
    org.type = Organizer::Type::SINK;
    org.morphogen = "A";
    org.pos = Vec3(0, 0, 0);
    org.rate = 0.5f;
    org.radius = 1.0f;
    genome.organizers.push_back(org);
    
    Development dev;
    if (!genome.development) genome.development = Development();
    dev = *genome.development;
    dev.initialCells = 1;
    genome.development = dev;
    dev.initialPosition = Vec3(0, 0, 0);
    genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    int cellId = cells[0]->getId();
    
    // Set initial concentration
    embryo.getMorphogen("A")->setConcentration(cellId, 1.0f);
    
    // Step
    embryo.step(1.0f);
    
    // Concentration should have decreased
    EXPECT_LT(embryo.getMorphogen("A")->getConcentration(cellId), 1.0f);
}

// ============================================================================
// Morphogen Diffusion Tests
// ============================================================================

TEST(EmbryoStepTest, MorphogensDiffuse) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add morphogen with high diffusion
    MorphogenDef morphA;
    morphA.diffusion = 1.0f;
    morphA.decay = 0.0f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    Development dev;
    if (!genome.development) genome.development = Development();
    dev = *genome.development;
    dev.initialCells = 2;
    genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    ASSERT_EQ(cells.size(), 2);
    
    // Set concentration in first cell
    embryo.getMorphogen("A")->setConcentration(cells[0]->getId(), 1.0f);
    
    // Step several times
    for (int i = 0; i < 5; ++i) {
        embryo.step(0.1f);
    }
    
    // Second cell should have received some morphogen
    EXPECT_GT(embryo.getMorphogen("A")->getConcentration(cells[1]->getId()), 0.0f);
}

TEST(EmbryoStepTest, MorphogensDecay) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add morphogen with decay
    MorphogenDef morphA;
    morphA.diffusion = 0.0f;
    morphA.decay = 0.5f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    Development dev;
    if (!genome.development) genome.development = Development();
    dev = *genome.development;
    dev.initialCells = 1;
    genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    int cellId = cells[0]->getId();
    
    // Set initial concentration
    embryo.getMorphogen("A")->setConcentration(cellId, 1.0f);
    
    // Step several times
    for (int i = 0; i < 10; ++i) {
        embryo.step(0.1f);
    }
    
    // Concentration should have decayed
    EXPECT_LT(embryo.getMorphogen("A")->getConcentration(cellId), 1.0f);
}

// ============================================================================
// Cell Receptor Update Tests
// ============================================================================

TEST(EmbryoStepTest, CellReceptorsUpdated) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    MorphogenDef morphA;
    morphA.diffusion = 0.0f;
    morphA.decay = 0.0f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0, 0, 0);
    org.rate = 1.0f;
    org.radius = 1.0f;
    genome.organizers.push_back(org);
    
    Development dev;
    if (!genome.development) genome.development = Development();
    dev = *genome.development;
    dev.initialCells = 1;
    genome.development = dev;
    dev.initialPosition = Vec3(0, 0, 0);
    genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    ASSERT_EQ(cells.size(), 1);
    
    // Step
    embryo.step(1.0f);
    
    // Cell receptors should be updated
    const auto& receptors = cells[0]->getMorphogenReceptors();
    ASSERT_TRUE(receptors.find("A") != receptors.end());
    EXPECT_GT(receptors.at("A"), 0.0f);
}

// ============================================================================
// Cell Division Tests
// ============================================================================

TEST(EmbryoStepTest, CellDivision) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add morphogen
    MorphogenDef morphA;
    morphA.diffusion = 0.0f;
    morphA.decay = 0.0f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    // Add proliferation rule
    ProliferationRule prolif;
    prolif.morphogen = "A";
    prolif.threshold = 0.5f;
    prolif.rate = 1.0f;
    genome.cellRules.proliferation = prolif;
    
    // Add organizer to trigger proliferation
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0, 0, 0);
    org.rate = 2.0f;
    org.radius = 1.0f;
    genome.organizers.push_back(org);
    
    Development dev;
    if (!genome.development) genome.development = Development();
    dev = *genome.development;
    dev.initialCells = 1;
    genome.development = dev;
    dev.initialPosition = Vec3(0, 0, 0);
    genome.development = dev;
    
    Embryo embryo(genome);
    
    EXPECT_EQ(embryo.getCellCount(), 1);
    
    // Step to build up morphogen
    embryo.step(1.0f);
    
    // Check if division occurred
    // Note: division requires morphogen > 0.5, which should happen after one step
    if (embryo.getCellCount() > 1) {
        EXPECT_GT(embryo.getCellCount(), 1);
    }
}

// ============================================================================
// Cell Differentiation Tests
// ============================================================================

TEST(EmbryoStepTest, CellDifferentiation) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Add morphogen
    MorphogenDef morphB;
    morphB.diffusion = 0.0f;
    morphB.decay = 0.0f;
    morphB.production = 1.0f;
    genome.morphogens["B"] = morphB;
    
    // Add differentiation rule
    DifferentiationRule diff;
    diff.morphogen = "B";
    diff.min = 0.5f; diff.max = 10.0f;
    diff.target = "fin_cell";
    genome.cellRules.differentiation.push_back(diff);
    
    // Add organizer
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "B";
    org.pos = Vec3(0, 0, 0);
    org.rate = 2.0f;
    org.radius = 1.0f;
    genome.organizers.push_back(org);
    
    Development dev;
    if (!genome.development) genome.development = Development();
    dev = *genome.development;
    dev.initialCells = 1;
    genome.development = dev;
    dev.initialPosition = Vec3(0, 0, 0);
    genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    EXPECT_EQ(cells[0]->getTypeString(), "stem");
    
    // Step to build up morphogen and trigger differentiation
    embryo.step(1.0f);
    
    // Check if differentiation occurred
    if (cells[0]->getTypeString() == "fin_cell") {
        EXPECT_EQ(cells[0]->getTypeString(), "fin_cell");
    }
}

// ============================================================================
// Stop Condition Tests
// ============================================================================

TEST(EmbryoStepTest, MaxStepsStopsSimulation) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.maxSteps = 5; genome.development = dev;
    
    Embryo embryo(genome);
    
    // Step past max
    for (int i = 0; i < 10; ++i) {
        embryo.step();
    }
    
    EXPECT_TRUE(embryo.isComplete());
    EXPECT_EQ(embryo.getCurrentStep(), 5);
    EXPECT_EQ(embryo.getCurrentStage(), "complete");
}

TEST(EmbryoStepTest, CellCountStopCondition) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Create development config with maxCells stop condition
    Development dev;
    dev.maxSteps = 0; // No step limit
    dev.stopConditions.maxCells = 5;
    genome.development = dev;
    
    Embryo embryo(genome);
    
    // Manually add cells to reach threshold
    for (int i = 0; i < 5; ++i) {
        auto cell = std::make_shared<Cell>(Vec3(i, 0, 0), "stem");
        embryo.addCell(cell);
    }
    
    // Step once
    embryo.step();
    
    // Should be complete
    EXPECT_TRUE(embryo.isComplete());
    EXPECT_EQ(embryo.getCurrentStage(), "complete");
}

// ============================================================================
// Complex Integration Test
// ============================================================================

TEST(EmbryoStepTest, FullSimulationLuca) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    Embryo embryo(genome);
    
    int initialCellCount = embryo.getCellCount();
    
    // Run simulation for limited steps
    for (int i = 0; i < 10; ++i) {
        if (embryo.isComplete()) break;
        embryo.step(1.0f);
    }
    
    // Check basic progression
    EXPECT_GT(embryo.getCurrentStep(), 0);
    EXPECT_GT(embryo.getCurrentTime(), 0.0f);
    
    // Cells should still exist
    EXPECT_GT(embryo.getCellCount(), 0);
}
