/**
 * @file test_meshgenerator_simple.cpp
 * @brief Test de génération de mesh à partir d'embryons simples (Phase 2.4)
 */

#include <gtest/gtest.h>
#include "biology/MeshGenerator.h"
#include "core/evo/Embryo.h"
#include "core/evo/GenomeEvo.h"

using namespace phenolab;

TEST(MeshGeneratorSimpleTest, EmptyEmbryoProducesEmptyMesh) {
    // Embryon vide
    Embryo embryo;
    
    GenomeEvo genome;
    genome.meta.id = "test";
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Pas de cellules = pas de géométrie
    EXPECT_EQ(phenotype.vertexCount(), 0);
    EXPECT_EQ(phenotype.triangleCount(), 0);
}

TEST(MeshGeneratorSimpleTest, SingleCellProducesMesh) {
    // Créer un embryon avec une seule cellule
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.meta.generation = 0;
    
    // Paramètres de rendu
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    
    // Couleur par défaut pour stem cells
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    // Générer le mesh
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Devrait avoir généré de la géométrie
    EXPECT_GT(phenotype.vertexCount(), 0);
    EXPECT_GT(phenotype.triangleCount(), 0);
    
    // Cohérence des données
    EXPECT_EQ(phenotype.vertices().size(), phenotype.normals().size());
    EXPECT_EQ(phenotype.vertices().size(), phenotype.colors().size());
    EXPECT_EQ(phenotype.indices().size() % 3, 0);  // Triangles complets
}

TEST(MeshGeneratorSimpleTest, MultipleCellsProduceLargerMesh) {
    GenomeEvo genome;
    genome.meta.id = "test";
    
    // Paramètres de rendu
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    // Créer embryon avec plusieurs cellules
    Embryo embryo(genome);
    
    // Ajouter manuellement quelques cellules
    for (int i = 0; i < 5; ++i) {
        Vec3 pos(i * 0.05f, 0, 0);
        auto cell = std::make_shared<Cell>(pos, "stem");
        embryo.addCell(cell);
    }
    
    // Générer le mesh
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Devrait avoir plus de géométrie qu'une seule cellule
    EXPECT_GT(phenotype.vertexCount(), 10);  // Au moins quelques vertices
    EXPECT_GT(phenotype.triangleCount(), 5);  // Au moins quelques triangles
    
    // Cohérence
    EXPECT_EQ(phenotype.vertices().size(), phenotype.normals().size());
    EXPECT_EQ(phenotype.vertices().size(), phenotype.colors().size());
}

TEST(MeshGeneratorSimpleTest, MetadataIsPreserved) {
    GenomeEvo genome;
    genome.meta.id = "test_genome";
    genome.meta.generation = 5;
    genome.meta.parents = {"parent1", "parent2"};
    
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    // Simuler quelques steps
    for (int i = 0; i < 10; ++i) {
        embryo.step(1.0f);
    }
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Vérifier que les métadonnées sont présentes
    EXPECT_TRUE(phenotype.hasEvoDevoMetadata());
    
    const auto& metadata = phenotype.getEvoDevoMetadata();
    EXPECT_EQ(metadata.genomeId, "test_genome");
    EXPECT_EQ(metadata.generation, 5);
    EXPECT_EQ(metadata.parents.size(), 2);
    EXPECT_EQ(metadata.finalCellCount, embryo.getCellCount());
    EXPECT_EQ(metadata.developmentSteps, embryo.getCurrentStep());
    EXPECT_TRUE(metadata.completedSuccessfully);
}

TEST(MeshGeneratorSimpleTest, NormalsAreValidUnitVectors) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Vérifier que toutes les normales sont unitaires (longueur ≈ 1)
    for (const auto& normal : phenotype.normals()) {
        float length = std::sqrt(normal.x * normal.x + 
                                 normal.y * normal.y + 
                                 normal.z * normal.z);
        EXPECT_NEAR(length, 1.0f, 0.01f);  // Tolérance de 1%
    }
}
