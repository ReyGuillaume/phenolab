// main.cpp - Entry point with genome test (Phase 1.1)
#include <iostream>
#include "utils/GenomeFactory.h"

int main(int argc, char* argv[]) {
    using namespace phenolab;
    
    std::cout << "=== PhenoLab v0.1.0 - Phase 1.2 ===" << std::endl;
    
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
    } else {
        std::cout << "Usage: phenolab-app --test-genome" << std::endl;
    }
    
    return 0;
}
