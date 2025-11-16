#include <gtest/gtest.h>
#include "renderer/MeshBuilder.h"
#include "core/Phenotype.h"
#include "core/BasicTypes.h"
// #include "developer/SimpleDeveloper.h"  // Ancien système supprimé
#include <GLFW/glfw3.h>

// OpenGL headers
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl3.h>
#else
#include <GL/gl.h>
#endif

using namespace phenolab;
using namespace PhenoLab;

// Fixture pour tests MeshBuilder (nécessite contexte OpenGL pour GLMesh)
class MeshBuilderTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

        window = glfwCreateWindow(800, 600, "MeshBuilder Test", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        glfwMakeContextCurrent(window);
        std::cout << "OpenGL initialized for MeshBuilder tests" << std::endl;
    }

    static void TearDownTestSuite() {
        if (window) {
            glfwDestroyWindow(window);
            window = nullptr;
        }
        glfwTerminate();
    }

    void SetUp() override {
        glfwMakeContextCurrent(window);
    }

    static GLFWwindow* window;
};

GLFWwindow* MeshBuilderTest::window = nullptr;

// Test 1: Conversion basique Phenotype → GLMesh
TEST_F(MeshBuilderTest, BasicConversion) {
    Phenotype phenotype;

    // Ajouter un triangle simple
    std::vector<Vec3> vertices = {
        {0.0, 1.0, 0.0},
        {-1.0, -1.0, 0.0},
        {1.0, -1.0, 0.0}
    };

    std::vector<Vec3> normals = {
        {0.0, 0.0, 1.0},
        {0.0, 0.0, 1.0},
        {0.0, 0.0, 1.0}
    };

    std::vector<Color> colors = {
        {1.0, 0.0, 0.0}, // Rouge
        {0.0, 1.0, 0.0}, // Vert
        {0.0, 0.0, 1.0}  // Bleu
    };

    std::vector<uint32_t> indices = {0, 1, 2};

    phenotype.addMesh(vertices, normals, colors, indices);

    // Ajouter material properties
    phenotype.roughness().push_back(0.5);
    phenotype.roughness().push_back(0.5);
    phenotype.roughness().push_back(0.5);
    
    phenotype.metallic().push_back(0.0);
    phenotype.metallic().push_back(0.0);
    phenotype.metallic().push_back(0.0);

    // Convertir en GLMesh
    GLMesh mesh = MeshBuilder::buildFromPhenotype(phenotype);

    // Vérifier counts
    EXPECT_EQ(mesh.getVertexCount(), 3);
    EXPECT_EQ(mesh.getIndexCount(), 3);
    EXPECT_TRUE(mesh.isUploaded());
}

// Test 2: Conversion avec données complètes (4.6)
TEST_F(MeshBuilderTest, ConversionWithMaterialProperties) {
    Phenotype phenotype;

    // Quad avec material properties
    std::vector<Vec3> vertices = {
        {-0.5, 0.5, 0.0},
        {0.5, 0.5, 0.0},
        {0.5, -0.5, 0.0},
        {-0.5, -0.5, 0.0}
    };

    std::vector<Vec3> normals = {
        {0.0, 0.0, 1.0},
        {0.0, 0.0, 1.0},
        {0.0, 0.0, 1.0},
        {0.0, 0.0, 1.0}
    };

    std::vector<Color> colors = {
        {0.8, 0.2, 0.1},
        {0.8, 0.2, 0.1},
        {0.8, 0.2, 0.1},
        {0.8, 0.2, 0.1}
    };

    std::vector<uint32_t> indices = {0, 1, 2, 0, 2, 3};

    phenotype.addMesh(vertices, normals, colors, indices);

    // Material properties variées
    phenotype.roughness().push_back(0.8); // Rugueux
    phenotype.roughness().push_back(0.3); // Lisse
    phenotype.roughness().push_back(0.5); // Moyen
    phenotype.roughness().push_back(0.7); // Rugueux

    phenotype.metallic().push_back(0.0); // Non-métallique
    phenotype.metallic().push_back(0.2); // Légèrement métallique
    phenotype.metallic().push_back(0.5); // Moyennement métallique
    phenotype.metallic().push_back(0.9); // Très métallique

    GLMesh mesh = MeshBuilder::buildFromPhenotype(phenotype);

    EXPECT_EQ(mesh.getVertexCount(), 4);
    EXPECT_EQ(mesh.getIndexCount(), 6);
    EXPECT_TRUE(mesh.isUploaded());
}

// Test 3: Validation - indices out of bounds
TEST_F(MeshBuilderTest, ValidationIndicesOutOfBounds) {
    Phenotype phenotype;

    std::vector<Vec3> vertices = {
        {0.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0}
    };

    std::vector<Vec3> normals = {
        {0.0, 0.0, 1.0},
        {0.0, 0.0, 1.0},
        {0.0, 0.0, 1.0}
    };

    std::vector<Color> colors = {
        {1.0, 1.0, 1.0},
        {1.0, 1.0, 1.0},
        {1.0, 1.0, 1.0}
    };

    // Index 5 est out of bounds (seulement 3 vertices)
    std::vector<uint32_t> indices = {0, 1, 5};

    phenotype.addMesh(vertices, normals, colors, indices);

    // La validation doit lancer une exception
    EXPECT_THROW(MeshBuilder::buildFromPhenotype(phenotype), std::runtime_error);
}

// Test 4: Validation - indices non-multiple de 3
TEST_F(MeshBuilderTest, ValidationIndicesNotMultipleOf3) {
    Phenotype phenotype;

    std::vector<Vec3> vertices = {
        {0.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {1.0, 1.0, 0.0}
    };

    std::vector<Vec3> normals(4, {0.0, 0.0, 1.0});
    std::vector<Color> colors(4, {1.0, 1.0, 1.0});

    // 5 indices (pas un multiple de 3)
    std::vector<uint32_t> indices = {0, 1, 2, 0, 3};

    phenotype.addMesh(vertices, normals, colors, indices);

    EXPECT_THROW(MeshBuilder::buildFromPhenotype(phenotype), std::runtime_error);
}

// Test 5: Bounding box calculation
TEST_F(MeshBuilderTest, BoundingBoxCalculation) {
    Phenotype phenotype;

    // Cube [-1, 1]^3
    std::vector<Vec3> vertices = {
        {-1.0, -1.0, -1.0},
        {1.0, -1.0, -1.0},
        {1.0, 1.0, -1.0},
        {-1.0, 1.0, -1.0},
        {-1.0, -1.0, 1.0},
        {1.0, -1.0, 1.0},
        {1.0, 1.0, 1.0},
        {-1.0, 1.0, 1.0}
    };

    std::vector<Vec3> normals(8, {0.0, 1.0, 0.0});
    std::vector<Color> colors(8, {1.0, 1.0, 1.0});
    std::vector<uint32_t> indices = {0, 1, 2}; // Juste un triangle pour test

    phenotype.addMesh(vertices, normals, colors, indices);

    BoundingBox bbox = MeshBuilder::calculateBoundingBox(phenotype);

    EXPECT_TRUE(bbox.isValid());
    EXPECT_FLOAT_EQ(bbox.minX, -1.0f);
    EXPECT_FLOAT_EQ(bbox.maxX, 1.0f);
    EXPECT_FLOAT_EQ(bbox.minY, -1.0f);
    EXPECT_FLOAT_EQ(bbox.maxY, 1.0f);
    EXPECT_FLOAT_EQ(bbox.minZ, -1.0f);
    EXPECT_FLOAT_EQ(bbox.maxZ, 1.0f);

    float cx, cy, cz;
    bbox.getCenter(cx, cy, cz);
    EXPECT_FLOAT_EQ(cx, 0.0f);
    EXPECT_FLOAT_EQ(cy, 0.0f);
    EXPECT_FLOAT_EQ(cz, 0.0f);

    // Rayon d'un cube [-1,1]^3 = distance centre → coin = sqrt(3)
    EXPECT_NEAR(bbox.getRadius(), std::sqrt(3.0f), 0.01f);
}

// Test 6: Phenotype vide
TEST_F(MeshBuilderTest, EmptyPhenotype) {
    Phenotype phenotype;

    // buildFromPhenotype avec phenotype vide devrait retourner GLMesh vide
    GLMesh mesh = MeshBuilder::buildFromPhenotype(phenotype);

    EXPECT_FALSE(mesh.isUploaded());
    EXPECT_EQ(mesh.getVertexCount(), 0);
    EXPECT_EQ(mesh.getIndexCount(), 0);
}

// Test 7: Fallback pour données manquantes
TEST_F(MeshBuilderTest, FallbackForMissingData) {
    Phenotype phenotype;

    // Seulement vertices et indices, pas de normals/colors/materials
    std::vector<Vec3> vertices = {
        {0.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.5, 1.0, 0.0}
    };

    std::vector<uint32_t> indices = {0, 1, 2};

    // Ajouter directement aux vectors (pas via addMesh qui crée normals/colors)
    phenotype.vertices() = vertices;
    phenotype.indices() = indices;
    // normals, colors, roughness, metallic restent vides

    // Conversion doit fonctionner avec valeurs par défaut
    GLMesh mesh = MeshBuilder::buildFromPhenotype(phenotype);

    EXPECT_TRUE(mesh.isUploaded());
    EXPECT_EQ(mesh.getVertexCount(), 3);
    EXPECT_EQ(mesh.getIndexCount(), 3);
}

// Test 8: Validation NaN dans vertices
TEST_F(MeshBuilderTest, ValidationNaNInVertices) {
    Phenotype phenotype;

    std::vector<Vec3> vertices = {
        {0.0, 0.0, 0.0},
        {std::nan(""), 0.0, 0.0}, // NaN
        {0.0, 1.0, 0.0}
    };

    std::vector<Vec3> normals(3, {0.0, 0.0, 1.0});
    std::vector<Color> colors(3, {1.0, 1.0, 1.0});
    std::vector<uint32_t> indices = {0, 1, 2};

    phenotype.addMesh(vertices, normals, colors, indices);

    EXPECT_THROW(MeshBuilder::buildFromPhenotype(phenotype), std::runtime_error);
}

// Test 9: Large mesh (performance test)
TEST_F(MeshBuilderTest, LargeMesh) {
    Phenotype phenotype;

    // Générer un mesh avec 10000 vertices
    size_t count = 10000;
    std::vector<Vec3> vertices;
    std::vector<Vec3> normals;
    std::vector<Color> colors;
    std::vector<uint32_t> indices;

    vertices.reserve(count);
    normals.reserve(count);
    colors.reserve(count);
    
    for (size_t i = 0; i < count; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(count);
        vertices.push_back({t, std::sin(t * 10.0f), std::cos(t * 10.0f)});
        normals.push_back({0.0, 1.0, 0.0});
        colors.push_back({t, 1.0f - t, 0.5f});
    }

    // Triangles (count-2 triangles pour une strip)
    for (size_t i = 0; i < count - 2; ++i) {
        indices.push_back(static_cast<uint32_t>(i));
        indices.push_back(static_cast<uint32_t>(i + 1));
        indices.push_back(static_cast<uint32_t>(i + 2));
    }

    phenotype.addMesh(vertices, normals, colors, indices);

    // Material properties
    for (size_t i = 0; i < count; ++i) {
        phenotype.roughness().push_back(0.5);
        phenotype.metallic().push_back(0.0);
    }

    GLMesh mesh = MeshBuilder::buildFromPhenotype(phenotype);

    EXPECT_EQ(mesh.getVertexCount(), count);
    EXPECT_TRUE(mesh.isUploaded());
}

// Test 10: Integration avec SimpleDeveloper - DÉSACTIVÉ (ancien système)
#if 0
TEST_F(MeshBuilderTest, IntegrationWithSimpleDeveloper) {
    // Créer genome simple
    Genome genome;
    genome.meta.id = "test-creature";
    
    Spine spine;
    spine.id = "main";
    spine.nodes.push_back({{0.0, 0.0, 0.0}, 0.2});
    spine.nodes.push_back({{0.0, 1.0, 0.0}, 0.2});
    spine.nodes.push_back({{0.0, 2.0, 0.0}, 0.1});
    
    spine.appearance.color = {0.5, 0.8, 0.2};
    spine.appearance.roughness = 0.6;
    spine.appearance.metallic = 0.1;
    
    genome.spines.push_back(spine);

    // Développer phenotype
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);

    EXPECT_GT(phenotype.vertices().size(), 0);
    EXPECT_GT(phenotype.indices().size(), 0);

    // Convertir en GLMesh
    GLMesh mesh = MeshBuilder::buildFromPhenotype(phenotype);

    EXPECT_TRUE(mesh.isUploaded());
    EXPECT_GT(mesh.getVertexCount(), 0);
    EXPECT_GT(mesh.getIndexCount(), 0);
}
#endif  // Fin désactivation test SimpleDeveloper
