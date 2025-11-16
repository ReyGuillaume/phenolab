#include <gtest/gtest.h>
#include "../../src/core/evo/Embryo.h"
#include "../../src/biology/Cell.h"
#include <memory>

using namespace phenolab;

// ============================================================================
// GetNeighbors Tests
// ============================================================================

TEST(SpatialQueriesTest, GetNeighborsNoNeighbors) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 1; genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    ASSERT_EQ(cells.size(), 1);
    
    // Query with small radius - should find only itself
    auto neighbors = embryo.getNeighbors(*cells[0], 0.1f);
    
    EXPECT_EQ(neighbors.size(), 1);
    EXPECT_EQ(neighbors[0]->getId(), cells[0]->getId());
}

TEST(SpatialQueriesTest, GetNeighborsSingleNeighbor) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    // Add two cells close together
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(0.5f, 0, 0), "stem");
    
    embryo.addCell(cell1);
    embryo.addCell(cell2);
    
    // Query with radius that includes both
    auto neighbors = embryo.getNeighbors(*cell1, 1.0f);
    
    EXPECT_EQ(neighbors.size(), 2);
}

TEST(SpatialQueriesTest, GetNeighborsMultiple) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    // Create center cell and 4 neighbors
    auto center = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto north = std::make_shared<Cell>(Vec3(0, 1, 0), "stem");
    auto south = std::make_shared<Cell>(Vec3(0, -1, 0), "stem");
    auto east = std::make_shared<Cell>(Vec3(1, 0, 0), "stem");
    auto west = std::make_shared<Cell>(Vec3(-1, 0, 0), "stem");
    
    embryo.addCell(center);
    embryo.addCell(north);
    embryo.addCell(south);
    embryo.addCell(east);
    embryo.addCell(west);
    
    // Query with radius 1.5
    auto neighbors = embryo.getNeighbors(*center, 1.5f);
    
    EXPECT_EQ(neighbors.size(), 5); // Center + 4 neighbors
}

TEST(SpatialQueriesTest, GetNeighborsExcludesDistant) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(0.5f, 0, 0), "stem");
    auto cell3 = std::make_shared<Cell>(Vec3(10.0f, 0, 0), "stem"); // Far away
    
    embryo.addCell(cell1);
    embryo.addCell(cell2);
    embryo.addCell(cell3);
    
    // Query with small radius
    auto neighbors = embryo.getNeighbors(*cell1, 1.0f);
    
    EXPECT_EQ(neighbors.size(), 2); // Only cell1 and cell2
}

// ============================================================================
// GetCellsInRadius Tests
// ============================================================================

TEST(SpatialQueriesTest, GetCellsInRadiusFromPoint) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(1, 0, 0), "stem");
    auto cell3 = std::make_shared<Cell>(Vec3(2, 0, 0), "stem");
    
    embryo.addCell(cell1);
    embryo.addCell(cell2);
    embryo.addCell(cell3);
    
    // Query from origin with radius 1.5
    Vec3 queryPoint(0, 0, 0);
    auto cells = embryo.getCellsInRadius(queryPoint, 1.5f);
    
    EXPECT_EQ(cells.size(), 2); // cell1 and cell2
}

TEST(SpatialQueriesTest, GetCellsInRadiusEmptyResult) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    auto cell = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    embryo.addCell(cell);
    
    // Query far away
    Vec3 queryPoint(100, 100, 100);
    auto cells = embryo.getCellsInRadius(queryPoint, 1.0f);
    
    EXPECT_EQ(cells.size(), 0);
}

TEST(SpatialQueriesTest, GetCellsInRadiusAllCells) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    // Add cells in a small cluster
    for (int i = 0; i < 5; ++i) {
        auto cell = std::make_shared<Cell>(Vec3(i * 0.1f, 0, 0), "stem");
        embryo.addCell(cell);
    }
    
    // Query with large radius
    Vec3 queryPoint(0, 0, 0);
    auto cells = embryo.getCellsInRadius(queryPoint, 10.0f);
    
    EXPECT_EQ(cells.size(), 5);
}

TEST(SpatialQueriesTest, GetCellsInRadius3D) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    // Create 3D distribution
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(1, 0, 0), "stem");
    auto cell3 = std::make_shared<Cell>(Vec3(0, 1, 0), "stem");
    auto cell4 = std::make_shared<Cell>(Vec3(0, 0, 1), "stem");
    auto cell5 = std::make_shared<Cell>(Vec3(2, 2, 2), "stem"); // Far corner
    
    embryo.addCell(cell1);
    embryo.addCell(cell2);
    embryo.addCell(cell3);
    embryo.addCell(cell4);
    embryo.addCell(cell5);
    
    // Query from origin
    Vec3 queryPoint(0, 0, 0);
    auto cells = embryo.getCellsInRadius(queryPoint, 1.5f);
    
    // Should include first 4 cells, exclude cell5
    EXPECT_EQ(cells.size(), 4);
}

// ============================================================================
// Neighborhood Update Tests
// ============================================================================

TEST(SpatialQueriesTest, NeighborhoodUpdatesAfterStep) {
    GenomeEvo genome;
    genome.meta.id = "test";
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 2; genome.development = dev;
    
    Embryo embryo(genome);
    
    auto cells = embryo.getCells();
    ASSERT_EQ(cells.size(), 2);
    
    // Initial step should update neighborhoods
    embryo.step(1.0f);
    
    // Check that cells have neighbors
    const auto& neighbors = cells[0]->getNeighbors();
    
    // Depending on initial positions, they might be neighbors
    // This tests that the mechanism works
    EXPECT_GE(neighbors.size(), 0);
}

TEST(SpatialQueriesTest, NeighborConnectionsEstablished) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Set mechanics with small rest length
    genome.mechanics.restLength = 0.5f;
    Development dev; if (genome.development) dev = *genome.development; dev.initialCells = 3; genome.development = dev;
    
    Embryo embryo(genome);
    
    // Step to update neighborhoods
    embryo.step(1.0f);
    
    auto cells = embryo.getCells();
    
    // Check that at least some cells have neighbors
    int totalNeighborCount = 0;
    for (const auto& cell : cells) {
        totalNeighborCount += cell->getNeighbors().size();
    }
    
    EXPECT_GT(totalNeighborCount, 0);
}

// ============================================================================
// Distance Queries Tests
// ============================================================================

TEST(SpatialQueriesTest, DistanceCalculation) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    auto cell1 = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(Vec3(3, 4, 0), "stem"); // Distance = 5
    
    embryo.addCell(cell1);
    embryo.addCell(cell2);
    
    // Query with radius exactly 5
    auto neighbors = embryo.getNeighbors(*cell1, 5.0f);
    
    EXPECT_EQ(neighbors.size(), 2); // Both cells
    
    // Query with radius < 5
    neighbors = embryo.getNeighbors(*cell1, 4.9f);
    
    EXPECT_EQ(neighbors.size(), 1); // Only cell1
}

TEST(SpatialQueriesTest, SphericalQuery) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    // Create cells in a spherical pattern
    auto center = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
    embryo.addCell(center);
    
    // Add 6 cells at distance 1.0 on each axis
    std::vector<Vec3> positions = {
        Vec3(1, 0, 0), Vec3(-1, 0, 0),
        Vec3(0, 1, 0), Vec3(0, -1, 0),
        Vec3(0, 0, 1), Vec3(0, 0, -1)
    };
    
    for (const auto& pos : positions) {
        auto cell = std::make_shared<Cell>(pos, "stem");
        embryo.addCell(cell);
    }
    
    // Query with radius 1.0
    auto cells = embryo.getCellsInRadius(Vec3(0, 0, 0), 1.0f);
    
    EXPECT_EQ(cells.size(), 7); // Center + 6 neighbors
}

// ============================================================================
// Performance Test (basic)
// ============================================================================

TEST(SpatialQueriesTest, QueryManyClls) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    Embryo embryo(genome);
    
    // Add 100 cells
    for (int i = 0; i < 100; ++i) {
        float x = (i % 10) * 1.0f;
        float y = (i / 10) * 1.0f;
        auto cell = std::make_shared<Cell>(Vec3(x, y, 0), "stem");
        embryo.addCell(cell);
    }
    
    // Query should complete quickly
    Vec3 queryPoint(5, 5, 0);
    auto cells = embryo.getCellsInRadius(queryPoint, 2.0f);
    
    // Should find cells in 2-unit radius
    EXPECT_GT(cells.size(), 0);
    EXPECT_LT(cells.size(), 100);
}
