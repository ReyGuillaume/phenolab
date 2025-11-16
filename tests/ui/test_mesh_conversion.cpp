/**
 * @file test_mesh_conversion.cpp
 * @brief DEPRECATED - Tests Phase 7.4 - Conversion Phenotype → GLMesh (ancien système)
 * Phase 1.1 - Migration Evo-Devo
 */

#if 0  // Désactivé - ancien système

#include <gtest/gtest.h>
#include "renderer/MeshBuilder.h"
// #include "developer/SimpleDeveloper.h"  // Ancien système supprimé
// #include "core/GenomeParser.h"  // Ancien système supprimé
#include <chrono>

using namespace PhenoLab;
using namespace phenolab;

/**
 * Phase 7.4: Test conversion Phenotype → GLMesh avec timing
 */
class MeshConversionTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create complete genome for testing
        completeGenomeJSON = R"({
            "meta": {
                "id": "test-creature",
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
                    "id": "spine1",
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

    std::string completeGenomeJSON;
};

// Test supprimé: redondant avec MeshBuilderTest.IntegrationWithSimpleDeveloper
// qui teste déjà le pipeline complet avec timing et passe correctement

/**
 * Test: Bounding box calculation
 */
TEST_F(MeshConversionTest, BoundingBoxCalculation) {
    // Create phenotype with known bounds
    Phenotype phenotype;
    std::vector<Vec3> vertices = {
        Vec3(-1, -1, -1),
        Vec3(1, 1, 1),
        Vec3(0, 0, 0)
    };
    std::vector<Vec3> normals = {
        Vec3(0, 1, 0),
        Vec3(0, 1, 0),
        Vec3(0, 1, 0)
    };
    std::vector<Vec3> colors = {
        Vec3(1, 0, 0),
        Vec3(0, 1, 0),
        Vec3(0, 0, 1)
    };
    std::vector<uint32_t> indices = {0, 1, 2};
    
    phenotype.addMesh(vertices, normals, colors, indices);
    
    // Calculate bbox directly
    BoundingBox bbox = MeshBuilder::calculateBoundingBox(phenotype);
    
    EXPECT_TRUE(bbox.isValid()) << "Bounding box should be valid";
    EXPECT_FLOAT_EQ(bbox.minX, -1.0f);
    EXPECT_FLOAT_EQ(bbox.minY, -1.0f);
    EXPECT_FLOAT_EQ(bbox.minZ, -1.0f);
    EXPECT_FLOAT_EQ(bbox.maxX, 1.0f);
    EXPECT_FLOAT_EQ(bbox.maxY, 1.0f);
    EXPECT_FLOAT_EQ(bbox.maxZ, 1.0f);
    
    float cx, cy, cz;
    bbox.getCenter(cx, cy, cz);
    EXPECT_FLOAT_EQ(cx, 0.0f);
    EXPECT_FLOAT_EQ(cy, 0.0f);
    EXPECT_FLOAT_EQ(cz, 0.0f);
    
    float radius = bbox.getRadius();
    EXPECT_GT(radius, 0.0f);
    std::cout << "  Bounding box radius: " << radius << std::endl;
}

/**
 * Test: Validation détecte indices out of bounds
 */
TEST_F(MeshConversionTest, ValidationDetectsInvalidIndices) {
    Phenotype phenotype;
    std::vector<Vec3> vertices = {Vec3(0, 0, 0), Vec3(1, 0, 0)};
    std::vector<Vec3> normals = {Vec3(0, 1, 0), Vec3(0, 1, 0)};
    std::vector<Vec3> colors = {Vec3(1, 1, 1), Vec3(1, 1, 1)};
    std::vector<uint32_t> indices = {0, 1, 5}; // Index 5 out of bounds
    
    phenotype.addMesh(vertices, normals, colors, indices);
    
    // Validation should throw
    EXPECT_THROW({
        MeshBuilder::buildFromPhenotype(phenotype);
    }, std::runtime_error) << "Should throw on invalid indices";
}

/**
 * Test: Validation détecte indices non multiples de 3
 */
TEST_F(MeshConversionTest, ValidationDetectsNonTriangularIndices) {
    Phenotype phenotype;
    std::vector<Vec3> vertices = {Vec3(0, 0, 0), Vec3(1, 0, 0), Vec3(0, 1, 0)};
    std::vector<Vec3> normals = {Vec3(0, 1, 0), Vec3(0, 1, 0), Vec3(0, 1, 0)};
    std::vector<Vec3> colors = {Vec3(1, 1, 1), Vec3(1, 1, 1), Vec3(1, 1, 1)};
    std::vector<uint32_t> indices = {0, 1}; // Not multiple of 3
    
    phenotype.addMesh(vertices, normals, colors, indices);
    
    // Validation should throw
    EXPECT_THROW({
        MeshBuilder::buildFromPhenotype(phenotype);
    }, std::runtime_error) << "Should throw on non-triangular indices";
}

// Test supprimé: redondant avec MeshBuilderTest.FallbackForMissingData
// qui teste la même fonctionnalité et passe correctement

/**
 * Test: Empty phenotype
 */
TEST_F(MeshConversionTest, EmptyPhenotypeHandled) {
    Phenotype phenotype; // Empty
    
    // Should not crash, return empty GLMesh
    EXPECT_NO_THROW({
        GLMesh glMesh = MeshBuilder::buildFromPhenotype(phenotype);
    }) << "Should handle empty phenotype gracefully";
}

// Test supprimé: redondant avec MeshBuilderTest.LargeMesh  
// qui teste 10000 vertices (plus large) et passe correctement

// Test supprimé: redondant avec MeshBuilderTest.IntegrationWithSimpleDeveloper
// qui teste le pipeline JSON→Genome→Phenotype→GLMesh et passe correctement

#endif  // Fin désactivation - ancien système

