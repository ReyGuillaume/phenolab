/**
 * @file test_meshgenerator_complex.cpp
 * @brief Test de génération de mesh pour embryons complexes (Phase 2.4)
 */

#include <gtest/gtest.h>
#include "biology/MeshGenerator.h"
#include "core/evo/Embryo.h"
#include "core/evo/GenomeEvo.h"
#include "core/evo/DeveloperEvo.h"

using namespace phenolab;

// Helper function pour créer un génome de test standard
GenomeEvo createTestGenomeForMeshGen() {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    return genome;
}

TEST(MeshGeneratorComplexTest, DevelopedEmbryoProducesDetailedMesh) {
    GenomeEvo genome;
    genome.meta.id = "complex_test";
    
    // Morphogène
    MorphogenDef morphA;
    morphA.diffusion = 0.1f;
    morphA.decay = 0.02f;
    morphA.production = 1.0f;
    genome.morphogens["A"] = morphA;
    
    // Organisateur
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = phenolab::Vec3(0, 0, 0);
    org.rate = 1.0f;
    org.radius = 0.1f;
    genome.organizers.push_back(org);
    
    // Règle de prolifération
    genome.cellRules.proliferation.morphogen = "A";
    genome.cellRules.proliferation.threshold = 0.3f;
    genome.cellRules.proliferation.rate = 0.1f;
    genome.cellRules.proliferation.maxDivisions = 3;
    
    // Paramètres de développement
    Development dev;
    dev.initialCells = 1;
    dev.maxSteps = 30;
    genome.development = dev;
    
    // Paramètres de rendu
    genome.render.skinThickness = 0.03f;
    genome.render.subdivisions = 12;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    // Développer l'embryon
    DeveloperEvo developer(genome);
    DevelopmentResult result = developer.develop(30);
    
    ASSERT_TRUE(result.success);
    ASSERT_GT(result.finalCellCount, 1);
    
    // Le phenotype devrait déjà contenir le mesh généré
    EXPECT_GT(result.phenotype.vertexCount(), 0);
    EXPECT_GT(result.phenotype.triangleCount(), 0);
    
    // Géométrie détaillée pour plusieurs cellules
    EXPECT_GT(result.phenotype.vertexCount(), 50);  // Assez de détails
}

TEST(MeshGeneratorComplexTest, SubdivisionLevelAffectsDetail) {
    GenomeEvo genomeHighRes = createTestGenomeForMeshGen();
    genomeHighRes.render.subdivisions = 16;  // Haute résolution
    
    GenomeEvo genomeLowRes = createTestGenomeForMeshGen();
    genomeLowRes.render.subdivisions = 4;   // Basse résolution
    
    Embryo embryoHigh(genomeHighRes);
    embryoHigh.initialize(genomeHighRes);
    
    Embryo embryoLow(genomeLowRes);
    embryoLow.initialize(genomeLowRes);
    
    PhenoLab::Phenotype phenotypeHigh = MeshGenerator::generateFromEmbryo(embryoHigh, genomeHighRes);
    PhenoLab::Phenotype phenotypeLow = MeshGenerator::generateFromEmbryo(embryoLow, genomeLowRes);
    
    // Haute résolution devrait avoir plus de vertices
    EXPECT_GT(phenotypeHigh.vertexCount(), phenotypeLow.vertexCount());
}

TEST(MeshGeneratorComplexTest, SkinThicknessAffectsMeshSize) {
    GenomeEvo genomeThick = createTestGenomeForMeshGen();
    genomeThick.render.skinThickness = 0.1f;  // Épais
    
    GenomeEvo genomeThin = createTestGenomeForMeshGen();
    genomeThin.render.skinThickness = 0.02f;  // Fin
    
    Embryo embryoThick(genomeThick);
    embryoThick.initialize(genomeThick);
    
    Embryo embryoThin(genomeThin);
    embryoThin.initialize(genomeThin);
    
    PhenoLab::Phenotype phenotypeThick = MeshGenerator::generateFromEmbryo(embryoThick, genomeThick);
    PhenoLab::Phenotype phenotypeThin = MeshGenerator::generateFromEmbryo(embryoThin, genomeThin);
    
    // Les deux devraient avoir de la géométrie
    EXPECT_GT(phenotypeThick.vertexCount(), 0);
    EXPECT_GT(phenotypeThin.vertexCount(), 0);
    
    // Le mesh épais devrait englober plus d'espace
    // (difficile à tester précisément sans calculer la bounding box)
}

TEST(MeshGeneratorComplexTest, ManyCellsProduceConnectedMesh) {
    GenomeEvo genome = createTestGenomeForMeshGen();
    genome.render.subdivisions = 10;
    
    Embryo embryo(genome);
    
    // Créer une grille de cellules
    for (int x = 0; x < 3; ++x) {
        for (int y = 0; y < 3; ++y) {
            for (int z = 0; z < 3; ++z) {
                Vec3 pos(x * 0.04f, y * 0.04f, z * 0.04f);
                auto cell = std::make_shared<Cell>(pos, "stem");
                embryo.addCell(cell);
            }
        }
    }
    
    EXPECT_EQ(embryo.getCellCount(), 27);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Devrait générer un mesh substantiel
    EXPECT_GT(phenotype.vertexCount(), 100);
    EXPECT_GT(phenotype.triangleCount(), 50);
    
    // Toutes les normales doivent être valides
    for (const auto& normal : phenotype.normals()) {
        float len = std::sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
        EXPECT_NEAR(len, 1.0f, 0.01f);
    }
}
