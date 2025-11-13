// test_glrenderer.cpp - Phase 4.1: Integration tests for OpenGL renderer
#include <gtest/gtest.h>
#include "renderer/GLRenderer.h"
#include "renderer/Camera.h"
#include "renderer/MeshExporter.h"
#include "developer/LSystemDeveloper.h"
#include "utils/GenomeFactory.h"
#include <random>

using namespace phenolab;

// Test: Build UI - GLRenderer peut être compilé
TEST(GLRendererBuild, CompilationSuccess) {
    // Ce test confirme que tous les headers sont accessibles
    GLRenderer renderer;
    EXPECT_TRUE(true);
}

// Test: Initialisation sans crash (mode headless impossible, donc on skip)
TEST(GLRendererBuild, InitializationDoesNotCrash) {
    // Note: Ce test échoue en environnement headless (CI sans display)
    // Il est marqué DISABLED pour éviter les échecs en CI
    GTEST_SKIP() << "Skipping OpenGL initialization test (requires display)";
    
    GLRenderer renderer;
    RenderParams params;
    params.windowWidth = 800;
    params.windowHeight = 600;
    
    // En environnement graphique, cela devrait fonctionner
    bool success = renderer.initialize(params);
    EXPECT_TRUE(success);
    
    renderer.shutdown();
}

// Test: Chargement de mesh
TEST(GLRendererBuild, MeshLoadingAPI) {
    // Créer un mesh simple
    Mesh mesh;
    mesh.vertices = {0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};
    mesh.normals = {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};
    mesh.colors = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    mesh.indices = {0, 1, 2};
    
    EXPECT_TRUE(mesh.isValid());
    EXPECT_EQ(mesh.getVertexCount(), 3);
    EXPECT_EQ(mesh.getTriangleCount(), 1);
}

// Test: Pipeline complet génome→phénotype→mesh
TEST(GLRendererBuild, CompletePipelineGenomeToMesh) {
    // Créer un génome
    Genome genome = GenomeFactory::createLaminariaGenome();
    EXPECT_GT(genome.genes.size(), 0);
    
    // Développer le phénotype
    std::mt19937 rng(42);
    LSystemDeveloper developer;
    Phenotype phenotype = developer.develop(genome, rng);
    EXPECT_GT(phenotype.nodes.size(), 0);
    
    // Générer le mesh
    MeshExporter exporter;
    Mesh mesh = exporter.generateMesh(phenotype);
    EXPECT_TRUE(mesh.isValid());
    EXPECT_GT(mesh.getVertexCount(), 0);
    EXPECT_GT(mesh.getTriangleCount(), 0);
}

// Test: Camera par défaut
TEST(GLRendererBuild, CameraDefaultState) {
    Camera camera;
    
    auto pos = camera.getPosition();
    auto target = camera.getTarget();
    
    // La caméra doit être à une position valide
    EXPECT_TRUE(std::isfinite(pos[0]));
    EXPECT_TRUE(std::isfinite(pos[1]));
    EXPECT_TRUE(std::isfinite(pos[2]));
    
    // Le target par défaut est l'origine
    EXPECT_FLOAT_EQ(target[0], 0.0f);
    EXPECT_FLOAT_EQ(target[1], 0.0f);
    EXPECT_FLOAT_EQ(target[2], 0.0f);
}

// Test: Camera rotation
TEST(GLRendererBuild, CameraRotation) {
    Camera camera;
    
    auto pos1 = camera.getPosition();
    camera.rotate(0.1f, 0.0f);
    auto pos2 = camera.getPosition();
    
    // La position doit changer
    bool changed = (pos1[0] != pos2[0]) || (pos1[1] != pos2[1]) || (pos1[2] != pos2[2]);
    EXPECT_TRUE(changed);
}

// Test: Camera zoom
TEST(GLRendererBuild, CameraZoom) {
    Camera camera;
    
    float dist1 = camera.getDistance();
    camera.zoom(1.0f);
    float dist2 = camera.getDistance();
    
    // La distance doit changer
    EXPECT_NE(dist1, dist2);
}

// Test: Camera reset
TEST(GLRendererBuild, CameraReset) {
    Camera camera;
    
    // Modifier la caméra
    camera.rotate(0.5f, 0.3f);
    camera.zoom(2.0f);
    
    // Reset
    camera.reset();
    
    auto pos = camera.getPosition();
    EXPECT_TRUE(std::isfinite(pos[0]));
    EXPECT_TRUE(std::isfinite(pos[1]));
    EXPECT_TRUE(std::isfinite(pos[2]));
}

// Test: Matrices de vue et projection
TEST(GLRendererBuild, CameraMatrices) {
    Camera camera;
    
    float viewMatrix[16];
    float projMatrix[16];
    
    camera.getViewMatrix(viewMatrix);
    camera.getProjectionMatrix(projMatrix, 16.0f / 9.0f);
    
    // Vérifier que les matrices contiennent des valeurs finies
    for (int i = 0; i < 16; ++i) {
        EXPECT_TRUE(std::isfinite(viewMatrix[i]));
        EXPECT_TRUE(std::isfinite(projMatrix[i]));
    }
}

// Test de stabilité : plusieurs itérations de développement
TEST(GLRendererBuild, MultipleGenerations) {
    Genome genome = GenomeFactory::createLaminariaGenome();
    MeshExporter exporter;
    
    for (int i = 0; i < 5; ++i) {
        std::mt19937 rng(i);
        LSystemDeveloper developer;
        Phenotype phenotype = developer.develop(genome, rng);
        Mesh mesh = exporter.generateMesh(phenotype);
        
        EXPECT_TRUE(mesh.isValid());
        EXPECT_GT(mesh.getVertexCount(), 0);
    }
}
