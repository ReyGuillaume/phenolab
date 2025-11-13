// main.cpp - Entry point with genome test and renderer (Phase 4.1)
#include <iostream>
#include <random>
#include "utils/GenomeFactory.h"
#include "developer/SimpleDeveloper.h"
#include "developer/LSystemDeveloper.h"
#include "renderer/MeshExporter.h"
#include "renderer/GLRenderer.h"

int main(int argc, char* argv[]) {
    using namespace phenolab;
    
    std::cout << "=== PhenoLab v0.1.0 - Phase 4.1 ===" << std::endl;
    
    if (argc > 1 && std::string(argv[1]) == "--test-genome") {
        std::cout << "\n--- Testing Laminaria Genome (Factory) ---" << std::endl;
        Genome laminaria = GenomeFactory::createLaminariaGenome();
        std::cout << "Genes count: " << laminaria.genes.size() << std::endl;
        std::cout << "Blocks count: " << laminaria.geneBlocks.size() << std::endl;
        std::cout << "Growth bias: " << laminaria.getGene("growth_bias").value << std::endl;
        
        std::cout << "\n--- Testing JSON Serialization ---" << std::endl;
        std::string json = laminaria.serialize();
        std::cout << "Serialized " << json.length() << " characters" << std::endl;
        
        std::cout << "\n--- Testing JSON Deserialization ---" << std::endl;
        Genome loaded;
        if (loaded.deserialize(json)) {
            std::cout << "Deserialized successfully!" << std::endl;
            std::cout << "Genes count: " << loaded.genes.size() << std::endl;
            std::cout << "Growth bias: " << loaded.getGene("growth_bias").value << std::endl;
        }
        
        std::cout << "\n--- Testing Text Format ---" << std::endl;
        std::string textGenome = R"(
            mutationRate=0.025
            growth_bias=0.75
            symmetry_factor=0.88
            pigment_green=0.7
        )";
        Genome fromText;
        if (fromText.deserializeText(textGenome)) {
            std::cout << "Text format loaded successfully!" << std::endl;
            std::cout << "Genes count: " << fromText.genes.size() << std::endl;
            std::cout << "Mutation rate: " << fromText.mutationRate << std::endl;
        }
    } else if (argc > 1 && std::string(argv[1]) == "--render") {
        std::cout << "\n--- Rendering Laminaria Phenotype ---" << std::endl;
        
        // Créer un génome
        Genome genome = GenomeFactory::createLaminariaGenome();
        
        // Développer le phénotype
        std::mt19937 rng(42);
        LSystemDeveloper developer;
        Phenotype phenotype = developer.develop(genome, rng);
        std::cout << "Phenotype generated: " << phenotype.nodes.size() << " nodes" << std::endl;
        
        // Générer le mesh
        MeshExporter exporter;
        Mesh mesh = exporter.generateMesh(phenotype);
        std::cout << "Mesh generated: " << mesh.vertices.size() / 3 << " vertices" << std::endl;
        
        // Initialiser le renderer avec UI
        GLRenderer renderer;
        RenderParams params;
        params.windowTitle = "PhenoLab - Interactive Editor";
        params.windowWidth = 1600;
        params.windowHeight = 900;
        params.enableUI = true;
        
        if (!renderer.initialize(params)) {
            std::cerr << "Failed to initialize renderer" << std::endl;
            return 1;
        }
        
        // Charger le mesh
        if (!renderer.loadMesh(mesh)) {
            std::cerr << "Failed to load mesh" << std::endl;
            return 1;
        }
        
        std::cout << "\n=== Interactive Mode ===" << std::endl;
        std::cout << "  Edit genome in the UI panel" << std::endl;
        std::cout << "  Click 'Generate Phenotype' to update" << std::endl;
        std::cout << "\n=== 3D Controls ===" << std::endl;
        std::cout << "  Left mouse: Rotate camera" << std::endl;
        std::cout << "  Right mouse: Pan camera" << std::endl;
        std::cout << "  Scroll: Zoom" << std::endl;
        std::cout << "  R: Reset camera" << std::endl;
        std::cout << "  L: Toggle lighting" << std::endl;
        std::cout << "  W: Toggle wireframe" << std::endl;
        std::cout << "  ESC: Exit" << std::endl;
        
        // Boucle de rendu
        renderer.renderLoop();
        
    } else {
        std::cout << "Usage: phenolab-app [--test-genome | --render]" << std::endl;
        std::cout << "  --test-genome: Test genome serialization/deserialization" << std::endl;
        std::cout << "  --render: Render a 3D phenotype in OpenGL window" << std::endl;
    }
    
    return 0;
}
