/**
 * @file test_phenotype_integration.cpp
 * @brief Test d'intégration Phenotype avec MeshBuilder et GLMesh (Phase 2.4)
 */

#include <gtest/gtest.h>
#include "core/Phenotype.h"
#include "renderer/MeshBuilder.h"
#include "biology/MeshGenerator.h"
#include "core/evo/Embryo.h"
#include "core/evo/GenomeEvo.h"

using namespace phenolab;

TEST(PhenotypeIntegrationTest, PhenotypeIsCompatibleWithMeshBuilder) {
    // Créer un phenotype avec MeshGenerator
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    ASSERT_GT(phenotype.vertexCount(), 0);
    
    // MeshBuilder devrait pouvoir utiliser ce Phenotype
    MeshBuilder builder;
    BoundingBox bbox = builder.calculateBoundingBox(phenotype);
    
    // La bounding box devrait être valide
    EXPECT_LT(bbox.minX, bbox.maxX);
    EXPECT_LT(bbox.minY, bbox.maxY);
    EXPECT_LT(bbox.minZ, bbox.maxZ);
}

TEST(PhenotypeIntegrationTest, PhenotypeHasConsistentData) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    
    // Quelques cellules
    for (int i = 0; i < 3; ++i) {
        auto cell = std::make_shared<Cell>(phenolab::Vec3(i * 0.05f, 0, 0), "stem");
        embryo.addCell(cell);
    }
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Cohérence des tailles
    EXPECT_EQ(phenotype.vertices().size(), phenotype.normals().size());
    EXPECT_EQ(phenotype.vertices().size(), phenotype.colors().size());
    
    // Les indices doivent référencer des vertices valides
    for (uint32_t index : phenotype.indices()) {
        EXPECT_LT(index, phenotype.vertices().size());
    }
    
    // Nombre de triangles complets
    EXPECT_EQ(phenotype.indices().size() % 3, 0);
}

TEST(PhenotypeIntegrationTest, EvoDevoMetadataAccessible) {
    GenomeEvo genome;
    genome.meta.id = "integration_test";
    genome.meta.generation = 10;
    genome.meta.parents = {"parent1", "parent2"};
    
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    // Simuler du développement
    for (int i = 0; i < 5; ++i) {
        embryo.step(1.0f);
    }
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Métadonnées devraient être présentes
    EXPECT_TRUE(phenotype.hasEvoDevoMetadata());
    
    const auto& metadata = phenotype.getEvoDevoMetadata();
    EXPECT_EQ(metadata.genomeId, "integration_test");
    EXPECT_EQ(metadata.generation, 10);
    EXPECT_EQ(metadata.parents.size(), 2);
    EXPECT_GT(metadata.finalCellCount, 0);
    EXPECT_GT(metadata.developmentSteps, 0);
}

TEST(PhenotypeIntegrationTest, MultipleEmbryosSameGenome) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    // Deux embryons différents avec le même génome
    Embryo embryo1(genome);
    embryo1.initialize(genome);
    
    Embryo embryo2(genome);
    embryo2.initialize(genome);
    embryo2.step(1.0f);  // Un peu plus développé
    
    PhenoLab::Phenotype phenotype1 = MeshGenerator::generateFromEmbryo(embryo1, genome);
    PhenoLab::Phenotype phenotype2 = MeshGenerator::generateFromEmbryo(embryo2, genome);
    
    // Les deux devraient avoir de la géométrie
    EXPECT_GT(phenotype1.vertexCount(), 0);
    EXPECT_GT(phenotype2.vertexCount(), 0);
    
    // Ils peuvent avoir des counts différents (développement différent)
    // mais tous deux devraient être cohérents
    EXPECT_EQ(phenotype1.vertices().size(), phenotype1.normals().size());
    EXPECT_EQ(phenotype2.vertices().size(), phenotype2.normals().size());
}

TEST(PhenotypeIntegrationTest, ClearAndReuse) {
    PhenoLab::Phenotype phenotype;
    
    // Remplir avec des données
    std::vector<PhenoLab::Vec3> vertices = {{0,0,0}, {1,0,0}, {0,1,0}};
    std::vector<PhenoLab::Vec3> normals = {{0,0,1}, {0,0,1}, {0,0,1}};
    std::vector<PhenoLab::Color> colors = {{1,0,0}, {0,1,0}, {0,0,1}};
    std::vector<uint32_t> indices = {0, 1, 2};
    
    phenotype.addMesh(vertices, normals, colors, indices);
    
    EXPECT_EQ(phenotype.vertexCount(), 3);
    EXPECT_EQ(phenotype.triangleCount(), 1);
    
    // Clear
    phenotype.clear();
    
    EXPECT_EQ(phenotype.vertexCount(), 0);
    EXPECT_EQ(phenotype.triangleCount(), 0);
    
    // Réutiliser
    phenotype.addMesh(vertices, normals, colors, indices);
    
    EXPECT_EQ(phenotype.vertexCount(), 3);
    EXPECT_EQ(phenotype.triangleCount(), 1);
}

TEST(PhenotypeIntegrationTest, AddMultipleMeshes) {
    PhenoLab::Phenotype phenotype;
    
    // Premier mesh
    std::vector<PhenoLab::Vec3> vertices1 = {{0,0,0}, {1,0,0}, {0,1,0}};
    std::vector<PhenoLab::Vec3> normals1 = {{0,0,1}, {0,0,1}, {0,0,1}};
    std::vector<PhenoLab::Color> colors1 = {{1,0,0}, {0,1,0}, {0,0,1}};
    std::vector<uint32_t> indices1 = {0, 1, 2};
    
    phenotype.addMesh(vertices1, normals1, colors1, indices1);
    
    // Deuxième mesh
    std::vector<PhenoLab::Vec3> vertices2 = {{2,0,0}, {3,0,0}, {2,1,0}};
    std::vector<PhenoLab::Vec3> normals2 = {{0,0,1}, {0,0,1}, {0,0,1}};
    std::vector<PhenoLab::Color> colors2 = {{1,1,0}, {1,0,1}, {0,1,1}};
    std::vector<uint32_t> indices2 = {0, 1, 2};
    
    phenotype.addMesh(vertices2, normals2, colors2, indices2);
    
    // Devrait avoir les deux meshes combinés
    EXPECT_EQ(phenotype.vertexCount(), 6);
    EXPECT_EQ(phenotype.triangleCount(), 2);
    
    // Les indices devraient être correctement offsettés
    const auto& indices = phenotype.indices();
    EXPECT_LT(indices[0], 6);
    EXPECT_LT(indices[3], 6);
    EXPECT_GE(indices[3], 3);  // Le deuxième mesh commence à index 3
}
