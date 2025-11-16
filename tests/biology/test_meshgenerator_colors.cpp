/**
 * @file test_meshgenerator_colors.cpp
 * @brief Test de génération des couleurs selon les types cellulaires (Phase 2.4)
 */

#include <gtest/gtest.h>
#include "biology/MeshGenerator.h"
#include "core/evo/Embryo.h"
#include "core/evo/GenomeEvo.h"

using namespace phenolab;

TEST(MeshGeneratorColorsTest, DefaultStemCellColor) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    
    // Couleur par défaut pour stem
    genome.render.colors["stem"] = phenolab::Color(0.9f, 0.9f, 0.9f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    ASSERT_GT(phenotype.colors().size(), 0);
    
    // Les couleurs devraient être proches du gris clair
    for (const auto& color : phenotype.colors()) {
        EXPECT_GT(color.r, 0.7f);
        EXPECT_GT(color.g, 0.7f);
        EXPECT_GT(color.b, 0.7f);
    }
}

TEST(MeshGeneratorColorsTest, DifferentiatedCellsHaveDifferentColors) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    
    // Définir couleurs pour différents types
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);      // Gris
    genome.render.colors["type_A"] = phenolab::Color(1.0f, 0.0f, 0.0f);    // Rouge
    genome.render.colors["type_B"] = phenolab::Color(0.0f, 0.0f, 1.0f);    // Bleu
    
    Embryo embryo(genome);
    
    // Ajouter des cellules de différents types
    auto cell1 = std::make_shared<Cell>(phenolab::Vec3(0, 0, 0), "stem");
    auto cell2 = std::make_shared<Cell>(phenolab::Vec3(0.1f, 0, 0), "type_A");
    auto cell3 = std::make_shared<Cell>(phenolab::Vec3(0.2f, 0, 0), "type_B");
    
    embryo.addCell(cell1);
    embryo.addCell(cell2);
    embryo.addCell(cell3);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    ASSERT_GT(phenotype.colors().size(), 0);
    
    // Au moins quelques couleurs différentes devraient apparaître
    // (l'interpolation fait qu'on aura des gradients)
    bool hasReddish = false;
    bool hasBluish = false;
    
    for (const auto& color : phenotype.colors()) {
        // Rouge dominant
        if (color.r > 0.6f && color.g < 0.4f && color.b < 0.4f) {
            hasReddish = true;
        }
        // Bleu dominant
        if (color.b > 0.6f && color.r < 0.4f && color.g < 0.4f) {
            hasBluish = true;
        }
    }
    
    EXPECT_TRUE(hasReddish || hasBluish);  // Au moins une couleur distinctive
}

TEST(MeshGeneratorColorsTest, ColorInterpolationBetweenCells) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.08f;  // Assez épais pour interpoler
    genome.render.subdivisions = 10;
    genome.render.algorithm = "metaballs";
    
    // Deux couleurs extrêmes
    genome.render.colors["red"] = phenolab::Color(1.0f, 0.0f, 0.0f);
    genome.render.colors["blue"] = phenolab::Color(0.0f, 0.0f, 1.0f);
    
    Embryo embryo(genome);
    
    // Deux cellules éloignées
    auto cellRed = std::make_shared<Cell>(phenolab::Vec3(-0.1f, 0, 0), "red");
    auto cellBlue = std::make_shared<Cell>(phenolab::Vec3(0.1f, 0, 0), "blue");
    
    embryo.addCell(cellRed);
    embryo.addCell(cellBlue);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    ASSERT_GT(phenotype.colors().size(), 0);
    
    // Devrait y avoir des couleurs intermédiaires (violet/magenta)
    bool hasIntermediateColor = false;
    
    for (const auto& color : phenotype.colors()) {
        // Couleur intermédiaire: rouge et bleu tous deux présents
        if (color.r > 0.2f && color.b > 0.2f) {
            hasIntermediateColor = true;
            break;
        }
    }
    
    EXPECT_TRUE(hasIntermediateColor);
}

TEST(MeshGeneratorColorsTest, ColorsAreInValidRange) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    
    // Plusieurs cellules
    for (int i = 0; i < 10; ++i) {
        Vec3 pos(i * 0.03f, 0, 0);
        auto cell = std::make_shared<Cell>(pos, "stem");
        embryo.addCell(cell);
    }
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Toutes les couleurs doivent être dans [0, 1]
    for (const auto& color : phenotype.colors()) {
        EXPECT_GE(color.r, 0.0f);
        EXPECT_LE(color.r, 1.0f);
        EXPECT_GE(color.g, 0.0f);
        EXPECT_LE(color.g, 1.0f);
        EXPECT_GE(color.b, 0.0f);
        EXPECT_LE(color.b, 1.0f);
    }
}

TEST(MeshGeneratorColorsTest, UnknownCellTypeUsesDefaultColor) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    
    // Ne définir qu'une seule couleur
    genome.render.colors["stem"] = phenolab::Color(1.0f, 0.0f, 0.0f);
    // "unknown_type" n'est pas défini
    
    Embryo embryo(genome);
    
    auto cell = std::make_shared<Cell>(phenolab::Vec3(0, 0, 0), "unknown_type");
    embryo.addCell(cell);
    
    // Ne devrait pas crasher
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Devrait utiliser une couleur par défaut (gris)
    ASSERT_GT(phenotype.colors().size(), 0);
    
    // La couleur par défaut est généralement du gris
    const auto& color = phenotype.colors()[0];
    EXPECT_NEAR(color.r, 0.8f, 0.2f);
    EXPECT_NEAR(color.g, 0.8f, 0.2f);
    EXPECT_NEAR(color.b, 0.8f, 0.2f);
}
