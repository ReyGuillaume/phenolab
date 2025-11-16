#include <gtest/gtest.h>
#include "../../src/biology/Cell.h"
#include "../../src/core/evo/GenomeEvo.h"

using namespace phenolab;

// ============================================================================
// Cell Creation Tests
// ============================================================================

TEST(CellTest, DefaultConstructor) {
    Cell cell;
    
    EXPECT_EQ(cell.getType(), Cell::Type::STEM);
    EXPECT_EQ(cell.getTypeString(), "stem");
    EXPECT_EQ(cell.getPosition().x, 0.0f);
    EXPECT_EQ(cell.getPosition().y, 0.0f);
    EXPECT_EQ(cell.getPosition().z, 0.0f);
    EXPECT_EQ(cell.getAge(), 0.0f);
}

TEST(CellTest, ConstructorWithPosition) {
    Vec3 pos(1.0f, 2.0f, 3.0f);
    Cell cell(pos, "stem");
    
    EXPECT_EQ(cell.getPosition().x, 1.0f);
    EXPECT_EQ(cell.getPosition().y, 2.0f);
    EXPECT_EQ(cell.getPosition().z, 3.0f);
    EXPECT_EQ(cell.getTypeString(), "stem");
}

TEST(CellTest, ConstructorWithDifferentiatedType) {
    Vec3 pos(0, 0, 0);
    Cell cell(pos, "fin_cell");
    
    EXPECT_EQ(cell.getType(), Cell::Type::DIFFERENTIATED);
    EXPECT_EQ(cell.getTypeString(), "fin_cell");
}

TEST(CellTest, UniqueIds) {
    Cell cell1;
    Cell cell2;
    Cell cell3;
    
    EXPECT_NE(cell1.getId(), cell2.getId());
    EXPECT_NE(cell2.getId(), cell3.getId());
    EXPECT_NE(cell1.getId(), cell3.getId());
}

// ============================================================================
// Morphogen Receptor Tests
// ============================================================================

TEST(CellTest, SetMorphogenConcentration) {
    Cell cell;
    
    cell.setMorphogenConcentration("A", 0.5f);
    cell.setMorphogenConcentration("B", 1.2f);
    
    const auto& receptors = cell.getMorphogenReceptors();
    EXPECT_EQ(receptors.at("A"), 0.5f);
    EXPECT_EQ(receptors.at("B"), 1.2f);
}

TEST(CellTest, GeneticState) {
    Cell cell;
    
    cell.setGeneActive("gene1", true);
    cell.setGeneActive("gene2", false);
    
    const auto& state = cell.getGeneticState();
    EXPECT_TRUE(state.at("gene1"));
    EXPECT_FALSE(state.at("gene2"));
}

// ============================================================================
// Division Tests
// ============================================================================

TEST(CellTest, CanDivide) {
    Cell cell;
    cell.setMorphogenConcentration("A", 0.8f);
    
    ProliferationRule rule;
    rule.morphogen = "A";
    rule.threshold = 0.5f;
    rule.rate = 0.1f;
    
    EXPECT_TRUE(cell.canDivide(&rule));
}

TEST(CellTest, CannotDivideBelowThreshold) {
    Cell cell;
    cell.setMorphogenConcentration("A", 0.3f);
    
    ProliferationRule rule;
    rule.morphogen = "A";
    rule.threshold = 0.5f;
    
    rule.rate = 0.1f;
    
    EXPECT_FALSE(cell.canDivide(&rule));
}

TEST(CellTest, CannotDivideAboveThreshold) {
    Cell cell;
    cell.setMorphogenConcentration("A", 1.2f);
    
    ProliferationRule rule;
    rule.morphogen = "A";
    rule.threshold = 0.5f;
    
    rule.rate = 0.1f;
    
    EXPECT_FALSE(cell.canDivide(&rule));
}

TEST(CellTest, DivideCreatesNewCell) {
    auto parent = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    parent->setMorphogenConcentration("A", 0.5f);
    parent->setGeneActive("gene1", true);
    
    Vec3 direction(0, 1, 0);
    auto daughter = parent->divide(direction);
    
    ASSERT_NE(daughter, nullptr);
    EXPECT_NE(daughter->getId(), parent->getId());
    EXPECT_EQ(daughter->getTypeString(), "stem");
    
    // Check position is offset
    EXPECT_NE(daughter->getPosition().y, parent->getPosition().y);
    
    // Check inheritance
    EXPECT_EQ(daughter->getMorphogenReceptors().at("A"), 0.5f);
    EXPECT_EQ(daughter->getGeneticState().at("gene1"), true);
}

// ============================================================================
// Differentiation Tests
// ============================================================================

TEST(CellTest, ShouldDifferentiateSimpleRule) {
    Cell cell;
    cell.setMorphogenConcentration("B", 1.5f);
    
    DifferentiationRule rule;
    rule.morphogen = "B";
    rule.min = 1.0f;
    rule.max = 10.0f;
    rule.target = "fin_cell";
    
    EXPECT_TRUE(cell.shouldDifferentiate(rule));
}

TEST(CellTest, ShouldNotDifferentiateBelowThreshold) {
    Cell cell;
    cell.setMorphogenConcentration("B", 0.5f);
    
    DifferentiationRule rule;
    rule.morphogen = "B";
    rule.min = 1.0f;
    rule.max = 10.0f;
    rule.target = "fin_cell";
    
    EXPECT_FALSE(cell.shouldDifferentiate(rule));
}

TEST(CellTest, ShouldNotDifferentiateIfAlreadyTargetType) {
    Cell cell(Vec3(0, 0, 0), "fin_cell");
    cell.setMorphogenConcentration("B", 1.5f);
    
    DifferentiationRule rule;
    rule.morphogen = "B";
    rule.min = 1.0f;
    rule.max = 10.0f;
    rule.target = "fin_cell";
    
    EXPECT_FALSE(cell.shouldDifferentiate(rule));
}

TEST(CellTest, ShouldDifferentiateComplexRule) {
    Cell cell;
    cell.setMorphogenConcentration("A", 1.2f);
    cell.setMorphogenConcentration("B", 0.3f);
    
    DifferentiationRule rule;
    rule.target = "head_cell";
    
    MorphogenCondition condA;
    condA.morphogen = "A";
    condA.min = 1.0f;
    condA.max = 10.0f;
    
    MorphogenCondition condB;
    condB.morphogen = "B";
    condB.min = 0.0f;
    condB.max = 0.5f;
    
    rule.conditions = {condA, condB};
    
    EXPECT_TRUE(cell.shouldDifferentiate(rule));
}

TEST(CellTest, ShouldNotDifferentiateComplexRuleOneFails) {
    Cell cell;
    cell.setMorphogenConcentration("A", 1.2f);
    cell.setMorphogenConcentration("B", 0.8f);  // Fails second condition
    
    DifferentiationRule rule;
    rule.target = "head_cell";
    
    MorphogenCondition condA;
    condA.morphogen = "A";
    condA.min = 1.0f;
    condA.max = 10.0f;
    
    MorphogenCondition condB;
    condB.morphogen = "B";
    condB.min = 0.0f;
    condB.max = 0.5f;
    
    rule.conditions = {condA, condB};
    
    EXPECT_FALSE(cell.shouldDifferentiate(rule));
}

TEST(CellTest, Differentiate) {
    Cell cell;
    EXPECT_EQ(cell.getType(), Cell::Type::STEM);
    
    cell.differentiate("fin_cell");
    
    EXPECT_EQ(cell.getType(), Cell::Type::DIFFERENTIATED);
    EXPECT_EQ(cell.getTypeString(), "fin_cell");
    EXPECT_TRUE(cell.getGeneticState().at("fin_cell"));
}

// ============================================================================
// Mechanical Tests
// ============================================================================

TEST(CellTest, ApplyForce) {
    Cell cell;
    
    Vec3 force1(1.0f, 0.0f, 0.0f);
    Vec3 force2(0.0f, 1.0f, 0.0f);
    
    cell.applyForce(force1);
    cell.applyForce(force2);
    
    // Forces accumulate
    cell.updatePosition(1.0f);
    
    Vec3 vel = cell.getVelocity();
    EXPECT_GT(vel.x, 0.0f);
    EXPECT_GT(vel.y, 0.0f);
}

TEST(CellTest, UpdatePosition) {
    Cell cell;
    cell.setVelocity(Vec3(1.0f, 2.0f, 0.0f));
    
    Vec3 initialPos = cell.getPosition();
    cell.updatePosition(0.5f);
    Vec3 newPos = cell.getPosition();
    
    EXPECT_GT(newPos.x, initialPos.x);
    EXPECT_GT(newPos.y, initialPos.y);
}

TEST(CellTest, IncrementAge) {
    Cell cell;
    EXPECT_EQ(cell.getAge(), 0.0f);
    
    cell.incrementAge(1.0f);
    EXPECT_EQ(cell.getAge(), 1.0f);
    
    cell.incrementAge(0.5f);
    EXPECT_EQ(cell.getAge(), 1.5f);
}

// ============================================================================
// Neighbor Tests
// ============================================================================

TEST(CellTest, AddNeighbor) {
    auto cell1 = std::make_shared<Cell>();
    auto cell2 = std::make_shared<Cell>();
    
    cell1->addNeighbor(cell2);
    
    const auto& neighbors = cell1->getNeighbors();
    EXPECT_EQ(neighbors.size(), 1);
    
    auto locked = neighbors[0].lock();
    ASSERT_NE(locked, nullptr);
    EXPECT_EQ(locked->getId(), cell2->getId());
}

TEST(CellTest, AddNeighborNoDuplicate) {
    auto cell1 = std::make_shared<Cell>();
    auto cell2 = std::make_shared<Cell>();
    
    cell1->addNeighbor(cell2);
    cell1->addNeighbor(cell2);  // Try to add again
    
    const auto& neighbors = cell1->getNeighbors();
    EXPECT_EQ(neighbors.size(), 1);
}

TEST(CellTest, RemoveNeighbor) {
    auto cell1 = std::make_shared<Cell>();
    auto cell2 = std::make_shared<Cell>();
    auto cell3 = std::make_shared<Cell>();
    
    cell1->addNeighbor(cell2);
    cell1->addNeighbor(cell3);
    EXPECT_EQ(cell1->getNeighbors().size(), 2);
    
    cell1->removeNeighbor(cell2->getId());
    EXPECT_EQ(cell1->getNeighbors().size(), 1);
    
    auto locked = cell1->getNeighbors()[0].lock();
    ASSERT_NE(locked, nullptr);
    EXPECT_EQ(locked->getId(), cell3->getId());
}

TEST(CellTest, ClearDeadNeighbors) {
    auto cell1 = std::make_shared<Cell>();
    auto cell2 = std::make_shared<Cell>();
    
    cell1->addNeighbor(cell2);
    EXPECT_EQ(cell1->getNeighbors().size(), 1);
    
    // Reset cell2 (simulate deletion)
    cell2.reset();
    
    cell1->clearDeadNeighbors();
    EXPECT_EQ(cell1->getNeighbors().size(), 0);
}
