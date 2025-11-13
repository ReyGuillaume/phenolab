// main.cpp - Entry point with genome test (Phase 1.1)
#include <iostream>
#include "utils/GenomeFactory.h"

int main(int argc, char* argv[]) {
    using namespace phenolab;
    
    std::cout << "=== PhenoLab v0.1.0 - Phase 1.1 ===" << std::endl;
    
    if (argc > 1 && std::string(argv[1]) == "--test-genome") {
        std::cout << "\n--- Testing Laminaria Genome ---" << std::endl;
        Genome laminaria = GenomeFactory::createLaminariaGenome();
        std::cout << "Genes count: " << laminaria.genes.size() << std::endl;
        std::cout << "Blocks count: " << laminaria.geneBlocks.size() << std::endl;
        std::cout << "Growth bias: " << laminaria.getGene("growth_bias").value << std::endl;
        std::cout << "Symmetry: " << laminaria.getGene("symmetry_factor").value << std::endl;
        
        std::cout << "\n--- Testing Jellyfish Genome ---" << std::endl;
        Genome jellyfish = GenomeFactory::createJellyfishGenome();
        std::cout << "Genes count: " << jellyfish.genes.size() << std::endl;
        std::cout << "Blocks count: " << jellyfish.geneBlocks.size() << std::endl;
        std::cout << "Growth bias: " << jellyfish.getGene("growth_bias").value << std::endl;
        std::cout << "Opacity: " << jellyfish.getGene("opacity").value << std::endl;
        
        std::cout << "\n--- Testing Mutation ---" << std::endl;
        std::mt19937 rng(42);
        Genome child = laminaria;
        child.mutateChild(rng);
        std::cout << "Original growth_bias: " << laminaria.getGene("growth_bias").value << std::endl;
        std::cout << "Mutated growth_bias: " << child.getGene("growth_bias").value << std::endl;
    } else {
        std::cout << "Usage: phenolab-app --test-genome" << std::endl;
    }
    
    return 0;
}
