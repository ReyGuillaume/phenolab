// test_mesh_exporter.cpp - Phase 2.3 Mesh export tests
#include <gtest/gtest.h>
#include "renderer/MeshExporter.h"
#include "developer/SimpleDeveloper.h"
#include "developer/LSystemDeveloper.h"
#include "utils/GenomeFactory.h"
#include <fstream>
#include <random>

using namespace phenolab;

// Test: Mesh::isValid vérifie la cohérence
TEST(MeshExporter, MeshValidation) {
    Mesh mesh;
    
    // Mesh vide est valide
    EXPECT_TRUE(mesh.isValid());
    
    // Ajouter un triangle valide
    mesh.vertices = {0.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f};
    mesh.normals = {0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f};
    mesh.colors = {1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f};
    mesh.indices = {0, 1, 2};
    
    EXPECT_TRUE(mesh.isValid());
    EXPECT_EQ(mesh.getVertexCount(), 3);
    EXPECT_EQ(mesh.getTriangleCount(), 1);
}

// Test: Mesh invalide détecté
TEST(MeshExporter, InvalidMeshDetection) {
    Mesh mesh;
    
    // Vertices incomplets
    mesh.vertices = {0.0f, 0.0f}; // Seulement 2 composants
    EXPECT_FALSE(mesh.isValid());
    
    mesh.vertices = {0.0f, 0.0f, 0.0f};
    mesh.normals = {0.0f, 0.0f}; // Normales incomplètes
    EXPECT_FALSE(mesh.isValid());
    
    mesh.normals = {0.0f, 0.0f, 0.0f};
    mesh.colors = {1.0f, 0.0f}; // Couleurs incomplètes
    EXPECT_FALSE(mesh.isValid());
    
    mesh.colors = {1.0f, 0.0f, 0.0f};
    mesh.indices = {0, 1}; // Indices incomplets
    EXPECT_FALSE(mesh.isValid());
    
    mesh.indices = {0, 1, 5}; // Index hors limites
    EXPECT_FALSE(mesh.isValid());
}

// Test: generateMesh produit un mesh valide
TEST(MeshExporter, GenerateMeshFromPhenotype) {
    MeshExporter exporter;
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    Mesh mesh = exporter.generateMesh(phenotype);
    
    EXPECT_TRUE(mesh.isValid());
    EXPECT_GT(mesh.getVertexCount(), 0);
    EXPECT_GT(mesh.getTriangleCount(), 0);
}

// Test: mesh a des vertices, normales et couleurs cohérents
TEST(MeshExporter, MeshHasConsistentData) {
    MeshExporter exporter;
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createMinimalGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    Mesh mesh = exporter.generateMesh(phenotype);
    
    size_t vertexCount = mesh.getVertexCount();
    EXPECT_EQ(mesh.normals.size() / 3, vertexCount);
    EXPECT_EQ(mesh.colors.size() / 3, vertexCount);
    
    // Vérifier que tous les indices sont valides
    for (unsigned int idx : mesh.indices) {
        EXPECT_LT(idx, vertexCount);
    }
}

// Test: export OBJ crée un fichier
TEST(MeshExporter, ExportOBJCreatesFile) {
    MeshExporter exporter;
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createMinimalGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    Mesh mesh = exporter.generateMesh(phenotype);
    
    std::string filename = "/tmp/test_phenolab_export.obj";
    bool success = exporter.exportToOBJ(mesh, filename);
    
    EXPECT_TRUE(success);
    
    // Vérifier que le fichier existe
    std::ifstream file(filename);
    EXPECT_TRUE(file.good());
    file.close();
}

// Test: fichier OBJ a le bon format
TEST(MeshExporter, ExportedOBJHasValidFormat) {
    MeshExporter exporter;
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createMinimalGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    std::string filename = "/tmp/test_phenolab_format.obj";
    bool success = exporter.exportPhenotypeToOBJ(phenotype, filename);
    EXPECT_TRUE(success);
    
    // Lire et valider le contenu
    std::ifstream file(filename);
    ASSERT_TRUE(file.good());
    
    std::string line;
    int vertexCount = 0;
    int normalCount = 0;
    int faceCount = 0;
    
    while (std::getline(file, line)) {
        if (line.size() >= 2) {
            if (line[0] == 'v' && line[1] == ' ') {
                vertexCount++;
            } else if (line[0] == 'v' && line[1] == 'n') {
                normalCount++;
            } else if (line[0] == 'f' && line[1] == ' ') {
                faceCount++;
            }
        }
    }
    
    file.close();
    
    EXPECT_GT(vertexCount, 0);
    EXPECT_EQ(normalCount, vertexCount);
    EXPECT_GT(faceCount, 0);
}

// Test: export avec LSystemDeveloper
TEST(MeshExporter, ExportLSystemPhenotype) {
    MeshExporter exporter;
    LSystemDeveloper dev;
    Genome genome = GenomeFactory::createJellyfishGenome();
    std::mt19937 rng(123);
    
    Phenotype phenotype = dev.develop(genome, rng);
    Mesh mesh = exporter.generateMesh(phenotype);
    
    EXPECT_TRUE(mesh.isValid());
    EXPECT_GT(mesh.getVertexCount(), 0);
    
    std::string filename = "/tmp/test_phenolab_lsystem.obj";
    bool success = exporter.exportToOBJ(mesh, filename);
    EXPECT_TRUE(success);
}

// Test: résolution affecte le nombre de vertices
TEST(MeshExporter, ResolutionAffectsVertexCount) {
    MeshExporter exporterLow;
    exporterLow.setResolution(4);
    
    MeshExporter exporterHigh;
    exporterHigh.setResolution(16);
    
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createMinimalGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    Mesh meshLow = exporterLow.generateMesh(phenotype);
    Mesh meshHigh = exporterHigh.generateMesh(phenotype);
    
    // Plus haute résolution = plus de vertices
    EXPECT_LT(meshLow.getVertexCount(), meshHigh.getVertexCount());
}

// Test: phénotype vide ne produit pas de mesh invalide
TEST(MeshExporter, EmptyPhenotypeProducesEmptyMesh) {
    MeshExporter exporter;
    Phenotype emptyPhenotype;
    
    Mesh mesh = exporter.generateMesh(emptyPhenotype);
    
    // Le mesh devrait être vide mais valide
    EXPECT_TRUE(mesh.isValid());
    EXPECT_EQ(mesh.getVertexCount(), 0);
    EXPECT_EQ(mesh.getTriangleCount(), 0);
}

// Test: export OBJ d'un mesh invalide échoue
TEST(MeshExporter, ExportInvalidMeshFails) {
    MeshExporter exporter;
    Mesh invalidMesh;
    
    // Créer un mesh invalide
    invalidMesh.vertices = {0.0f, 0.0f}; // Incomplet
    
    std::string filename = "/tmp/test_phenolab_invalid.obj";
    bool success = exporter.exportToOBJ(invalidMesh, filename);
    
    EXPECT_FALSE(success);
}

// Test: export vers chemin invalide échoue gracieusement
TEST(MeshExporter, ExportToInvalidPathFails) {
    MeshExporter exporter;
    SimpleDeveloper dev;
    Genome genome = GenomeFactory::createMinimalGenome();
    std::mt19937 rng(42);
    
    Phenotype phenotype = dev.develop(genome, rng);
    
    // Chemin invalide (dossier inexistant)
    std::string filename = "/nonexistent_directory_12345/test.obj";
    bool success = exporter.exportPhenotypeToOBJ(phenotype, filename);
    
    EXPECT_FALSE(success);
}

// Test: comparaison des tailles de mesh entre SimpleDeveloper et LSystemDeveloper
TEST(MeshExporter, DifferentDevelopersProduceDifferentMeshSizes) {
    MeshExporter exporter;
    SimpleDeveloper simpleDev;
    LSystemDeveloper lsysDev;
    
    Genome genome = GenomeFactory::createLaminariaGenome();
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    
    Phenotype p1 = simpleDev.develop(genome, rng1);
    Phenotype p2 = lsysDev.develop(genome, rng2);
    
    Mesh mesh1 = exporter.generateMesh(p1);
    Mesh mesh2 = exporter.generateMesh(p2);
    
    // Les deux algorithmes produisent des meshes différents
    EXPECT_NE(mesh1.getVertexCount(), mesh2.getVertexCount());
}

// Test: couleurs du mesh correspondent aux couleurs du phénotype
TEST(MeshExporter, MeshColorsMatchPhenotypeColors) {
    MeshExporter exporter;
    
    // Créer un phénotype simple
    Phenotype phenotype;
    PhenotypeNode node;
    node.position[0] = 0.0f;
    node.position[1] = 0.0f;
    node.position[2] = 0.0f;
    node.scale[0] = 0.1f;
    node.scale[1] = 0.1f;
    node.scale[2] = 0.1f;
    node.color[0] = 0.9f; // Rouge vif
    node.color[1] = 0.2f;
    node.color[2] = 0.1f;
    phenotype.addNode(node);
    
    Mesh mesh = exporter.generateMesh(phenotype);
    
    // Vérifier qu'au moins certaines couleurs correspondent
    bool foundMatchingColor = false;
    for (size_t i = 0; i < mesh.getVertexCount(); ++i) {
        float r = mesh.colors[i * 3 + 0];
        float g = mesh.colors[i * 3 + 1];
        float b = mesh.colors[i * 3 + 2];
        
        // Vérifier si proche de la couleur du nœud
        if (std::abs(r - 0.9f) < 0.1f &&
            std::abs(g - 0.2f) < 0.1f &&
            std::abs(b - 0.1f) < 0.1f) {
            foundMatchingColor = true;
            break;
        }
    }
    
    EXPECT_TRUE(foundMatchingColor);
}
