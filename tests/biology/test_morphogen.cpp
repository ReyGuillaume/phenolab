#include <gtest/gtest.h>
#include "../../src/biology/Morphogen.h"
#include "../../src/biology/Cell.h"
#include <memory>
#include <cmath>

using namespace phenolab;

// ============================================================================
// Construction Tests
// ============================================================================

TEST(MorphogenTest, Constructor) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    EXPECT_EQ(morphogen.getName(), "A");
    EXPECT_EQ(morphogen.getDiffusion(), 0.5f);
    EXPECT_EQ(morphogen.getDecay(), 0.1f);
    EXPECT_EQ(morphogen.getProduction(), 1.0f);
}

TEST(MorphogenTest, InitialConcentrationIsZero) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    EXPECT_EQ(morphogen.getConcentration(0), 0.0f);
    EXPECT_EQ(morphogen.getConcentration(1), 0.0f);
    EXPECT_EQ(morphogen.getConcentration(999), 0.0f);
}

// ============================================================================
// Concentration Tests
// ============================================================================

TEST(MorphogenTest, SetConcentration) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.setConcentration(0, 1.5f);
    morphogen.setConcentration(1, 0.8f);
    
    EXPECT_EQ(morphogen.getConcentration(0), 1.5f);
    EXPECT_EQ(morphogen.getConcentration(1), 0.8f);
}

TEST(MorphogenTest, SetConcentrationNegativeClampsToZero) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.setConcentration(0, -1.0f);
    
    EXPECT_EQ(morphogen.getConcentration(0), 0.0f);
}

// ============================================================================
// Production Tests
// ============================================================================

TEST(MorphogenTest, ProduceAt) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.produceAt(0, 2.0f, 1.0f);  // rate=2.0, deltaTime=1.0
    
    EXPECT_EQ(morphogen.getConcentration(0), 2.0f);
}

TEST(MorphogenTest, ProduceAtAccumulates) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.produceAt(0, 1.0f, 1.0f);
    EXPECT_EQ(morphogen.getConcentration(0), 1.0f);
    
    morphogen.produceAt(0, 1.0f, 1.0f);
    EXPECT_EQ(morphogen.getConcentration(0), 2.0f);
}

TEST(MorphogenTest, ProduceAtMultipleSteps) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.produceAt(0, 0.5f, 0.1f);  // rate=0.5, deltaTime=0.1 -> +0.05
    EXPECT_FLOAT_EQ(morphogen.getConcentration(0), 0.05f);
    
    morphogen.produceAt(0, 0.5f, 0.1f);  // +0.05
    EXPECT_FLOAT_EQ(morphogen.getConcentration(0), 0.10f);
}

// ============================================================================
// Decay Tests
// ============================================================================

TEST(MorphogenTest, Decay) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.setConcentration(0, 1.0f);
    morphogen.decay(1.0f);  // decay rate 0.1, deltaTime 1.0
    
    // exp(-0.1 * 1.0) ≈ 0.9048
    EXPECT_NEAR(morphogen.getConcentration(0), 0.9048f, 0.001f);
}

TEST(MorphogenTest, DecayMultipleSteps) {
    Morphogen morphogen("A", 0.5f, 1.0f, 1.0f);  // High decay rate
    
    morphogen.setConcentration(0, 1.0f);
    
    for (int i = 0; i < 10; ++i) {
        morphogen.decay(0.1f);
    }
    
    // exp(-1.0 * 1.0) ≈ 0.3679
    EXPECT_NEAR(morphogen.getConcentration(0), 0.3679f, 0.01f);
}

TEST(MorphogenTest, DecayToZero) {
    Morphogen morphogen("A", 0.5f, 10.0f, 1.0f);  // Very high decay
    
    morphogen.setConcentration(0, 1.0f);
    morphogen.decay(1.0f);
    
    // Should decay to near zero
    EXPECT_LT(morphogen.getConcentration(0), 1e-4f);
}

TEST(MorphogenTest, DecayMultipleCells) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.setConcentration(0, 1.0f);
    morphogen.setConcentration(1, 2.0f);
    morphogen.setConcentration(2, 0.5f);
    
    morphogen.decay(1.0f);
    
    EXPECT_NEAR(morphogen.getConcentration(0), 0.9048f, 0.001f);
    EXPECT_NEAR(morphogen.getConcentration(1), 1.8097f, 0.001f);
    EXPECT_NEAR(morphogen.getConcentration(2), 0.4524f, 0.001f);
}

// ============================================================================
// Diffusion Tests
// ============================================================================

TEST(MorphogenTest, DiffusionSimple) {
    Morphogen morphogen("A", 1.0f, 0.0f, 1.0f);  // High diffusion, no decay
    
    // Create two neighboring cells
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(1, 0, 0), "stem");
    
    cell1->addNeighbor(cell2);
    cell2->addNeighbor(cell1);
    
    std::vector<std::shared_ptr<Cell>> cells = {cell1, cell2};
    
    // Set high concentration in cell1
    morphogen.setConcentration(cell1->getId(), 1.0f);
    morphogen.setConcentration(cell2->getId(), 0.0f);
    
    // Diffuse
    morphogen.diffuse(cells, 0.1f);
    
    // Cell2 should have increased
    EXPECT_GT(morphogen.getConcentration(cell2->getId()), 0.0f);
    // Cell1 should have decreased
    EXPECT_LT(morphogen.getConcentration(cell1->getId()), 1.0f);
}

TEST(MorphogenTest, DiffusionEquilibrium) {
    Morphogen morphogen("A", 1.0f, 0.0f, 1.0f);
    
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(1, 0, 0), "stem");
    
    cell1->addNeighbor(cell2);
    cell2->addNeighbor(cell1);
    
    std::vector<std::shared_ptr<Cell>> cells = {cell1, cell2};
    
    morphogen.setConcentration(cell1->getId(), 1.0f);
    morphogen.setConcentration(cell2->getId(), 1.0f);
    
    float conc1_before = morphogen.getConcentration(cell1->getId());
    float conc2_before = morphogen.getConcentration(cell2->getId());
    
    morphogen.diffuse(cells, 0.1f);
    
    // Should remain equal (no flux if concentrations are equal)
    EXPECT_FLOAT_EQ(morphogen.getConcentration(cell1->getId()), conc1_before);
    EXPECT_FLOAT_EQ(morphogen.getConcentration(cell2->getId()), conc2_before);
}

TEST(MorphogenTest, DiffusionMultipleNeighbors) {
    Morphogen morphogen("A", 1.0f, 0.0f, 1.0f);
    
    // Create center cell with 4 neighbors
    auto center = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto north = std::make_shared<Cell>(Vec3(0, 1, 0), "stem");
    auto south = std::make_shared<Cell>(Vec3(0, -1, 0), "stem");
    auto east = std::make_shared<Cell>(Vec3(1, 0, 0), "stem");
    auto west = std::make_shared<Cell>(Vec3(-1, 0, 0), "stem");
    
    center->addNeighbor(north);
    center->addNeighbor(south);
    center->addNeighbor(east);
    center->addNeighbor(west);
    
    north->addNeighbor(center);
    south->addNeighbor(center);
    east->addNeighbor(center);
    west->addNeighbor(center);
    
    std::vector<std::shared_ptr<Cell>> cells = {center, north, south, east, west};
    
    // High concentration in center
    morphogen.setConcentration(center->getId(), 1.0f);
    
    morphogen.diffuse(cells, 0.1f);
    
    // All neighbors should have received some morphogen
    EXPECT_GT(morphogen.getConcentration(north->getId()), 0.0f);
    EXPECT_GT(morphogen.getConcentration(south->getId()), 0.0f);
    EXPECT_GT(morphogen.getConcentration(east->getId()), 0.0f);
    EXPECT_GT(morphogen.getConcentration(west->getId()), 0.0f);
    
    // Center should have decreased
    EXPECT_LT(morphogen.getConcentration(center->getId()), 1.0f);
}

TEST(MorphogenTest, DiffusionChain) {
    Morphogen morphogen("A", 0.5f, 0.0f, 1.0f);
    
    // Create chain: cell1 -> cell2 -> cell3
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(1, 0, 0), "stem");
    auto cell3 = std::make_shared<Cell>(Vec3(2, 0, 0), "stem");
    
    cell1->addNeighbor(cell2);
    cell2->addNeighbor(cell1);
    cell2->addNeighbor(cell3);
    cell3->addNeighbor(cell2);
    
    std::vector<std::shared_ptr<Cell>> cells = {cell1, cell2, cell3};
    
    // Concentration only in cell1
    morphogen.setConcentration(cell1->getId(), 1.0f);
    
    // First diffusion: should reach cell2
    morphogen.diffuse(cells, 0.5f);
    EXPECT_GT(morphogen.getConcentration(cell2->getId()), 0.0f);
    
    // Second diffusion: should reach cell3
    morphogen.diffuse(cells, 0.5f);
    EXPECT_GT(morphogen.getConcentration(cell3->getId()), 0.0f);
}

// ============================================================================
// Combined Tests
// ============================================================================

TEST(MorphogenTest, ProductionDecayBalance) {
    Morphogen morphogen("A", 0.0f, 0.1f, 1.0f);  // No diffusion
    
    // Produce and decay should eventually balance
    for (int i = 0; i < 100; ++i) {
        morphogen.produceAt(0, 1.0f, 0.1f);  // +0.1 per step
        morphogen.decay(0.1f);
    }
    
    float finalConc = morphogen.getConcentration(0);
    
    // Should stabilize around production/decay ratio
    EXPECT_GT(finalConc, 0.5f);
    EXPECT_LT(finalConc, 2.0f);
}

TEST(MorphogenTest, Clear) {
    Morphogen morphogen("A", 0.5f, 0.1f, 1.0f);
    
    morphogen.setConcentration(0, 1.0f);
    morphogen.setConcentration(1, 2.0f);
    morphogen.setConcentration(2, 3.0f);
    
    morphogen.clear();
    
    EXPECT_EQ(morphogen.getConcentration(0), 0.0f);
    EXPECT_EQ(morphogen.getConcentration(1), 0.0f);
    EXPECT_EQ(morphogen.getConcentration(2), 0.0f);
}
