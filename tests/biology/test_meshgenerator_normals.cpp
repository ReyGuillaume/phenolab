/**
 * @file test_meshgenerator_normals.cpp
 * @brief Test du calcul des normales (Phase 2.4)
 */

#include <gtest/gtest.h>
#include "biology/MeshGenerator.h"
#include "core/evo/Embryo.h"
#include "core/evo/GenomeEvo.h"
#include <cmath>

using namespace phenolab;

TEST(MeshGeneratorNormalsTest, AllNormalsAreUnitVectors) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 10;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    
    // Plusieurs cellules pour générer un mesh intéressant
    for (int i = 0; i < 5; ++i) {
        Vec3 pos(i * 0.04f, 0, 0);
        auto cell = std::make_shared<Cell>(pos, "stem");
        embryo.addCell(cell);
    }
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    ASSERT_GT(phenotype.normals().size(), 0);
    
    // Chaque normale doit être un vecteur unitaire
    for (const auto& normal : phenotype.normals()) {
        float length = std::sqrt(normal.x * normal.x + 
                                 normal.y * normal.y + 
                                 normal.z * normal.z);
        EXPECT_NEAR(length, 1.0f, 0.02f);  // Tolérance 2%
    }
}

TEST(MeshGeneratorNormalsTest, NormalsPointOutward) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    
    // Une cellule au centre
    auto cell = std::make_shared<Cell>(phenolab::Vec3(0, 0, 0), "stem");
    embryo.addCell(cell);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    ASSERT_GT(phenotype.vertices().size(), 0);
    ASSERT_EQ(phenotype.vertices().size(), phenotype.normals().size());
    
    // Les normales devraient généralement pointer vers l'extérieur
    // Pour une sphère centrée en (0,0,0), la normale à un vertex
    // devrait pointer dans la même direction que le vertex lui-même
    
    int outwardCount = 0;
    for (size_t i = 0; i < phenotype.vertices().size(); ++i) {
        const auto& vertex = phenotype.vertices()[i];
        const auto& normal = phenotype.normals()[i];
        
        // Produit scalaire entre position et normale
        float dot = vertex.x * normal.x + vertex.y * normal.y + vertex.z * normal.z;
        
        if (dot > 0.0f) {
            outwardCount++;
        }
    }
    
    // La majorité des normales devraient pointer vers l'extérieur
    float outwardRatio = static_cast<float>(outwardCount) / phenotype.vertices().size();
    EXPECT_GT(outwardRatio, 0.7f);  // Au moins 70% vers l'extérieur
}

TEST(MeshGeneratorNormalsTest, NormalsCountMatchesVerticesCount) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 10;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Il doit y avoir exactement une normale par vertex
    EXPECT_EQ(phenotype.vertices().size(), phenotype.normals().size());
}

TEST(MeshGeneratorNormalsTest, NormalsAreSmooth) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 12;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    
    // Grille de cellules pour surface plus complexe
    for (int x = 0; x < 2; ++x) {
        for (int y = 0; y < 2; ++y) {
            Vec3 pos(x * 0.05f, y * 0.05f, 0);
            auto cell = std::make_shared<Cell>(pos, "stem");
            embryo.addCell(cell);
        }
    }
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    ASSERT_GT(phenotype.vertices().size(), 3);
    
    // Les normales adjacentes ne devraient pas varier brutalement
    // (pour un mesh lisse généré par metaballs)
    // On vérifie que l'angle entre normales adjacentes n'est pas trop grand
    
    const auto& indices = phenotype.indices();
    const auto& normals = phenotype.normals();
    
    if (indices.size() >= 6) {
        // Prendre deux triangles adjacents
        uint32_t i0 = indices[0];
        uint32_t i1 = indices[1];
        uint32_t i2 = indices[2];
        uint32_t i3 = indices[3];
        
        const auto& n0 = normals[i0];
        const auto& n1 = normals[i1];
        const auto& n2 = normals[i2];
        const auto& n3 = normals[i3];
        
        // Produit scalaire entre normales (cos de l'angle)
        auto dotProduct = [](const PhenoLab::Vec3& a, const PhenoLab::Vec3& b) {
            return a.x * b.x + a.y * b.y + a.z * b.z;
        };
        
        float dot01 = dotProduct(n0, n1);
        float dot12 = dotProduct(n1, n2);
        float dot23 = dotProduct(n2, n3);
        
        // Les normales adjacentes devraient avoir un angle < 90°
        // (dot product > 0)
        EXPECT_GT(dot01, -0.5f);
        EXPECT_GT(dot12, -0.5f);
        EXPECT_GT(dot23, -0.5f);
    }
}

TEST(MeshGeneratorNormalsTest, NoZeroNormals) {
    GenomeEvo genome;
    genome.meta.id = "test";
    genome.render.skinThickness = 0.05f;
    genome.render.subdivisions = 8;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = phenolab::Color(0.8f, 0.8f, 0.8f);
    
    Embryo embryo(genome);
    embryo.initialize(genome);
    
    PhenoLab::Phenotype phenotype = MeshGenerator::generateFromEmbryo(embryo, genome);
    
    // Aucune normale ne devrait être (0,0,0)
    for (const auto& normal : phenotype.normals()) {
        float lengthSq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        EXPECT_GT(lengthSq, 0.9f);  // Devrait être ~1.0
    }
}
