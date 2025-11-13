// GeneBlock.cpp - Implementation Phase 1.1
#include "biology/GeneBlock.h"

namespace phenolab {

void GeneBlock::mutate(std::mt19937 &rng) {
    std::normal_distribution<float> noise(0.0f, block_mutability);
    
    for (auto* gene : genes) {
        if (gene) {
            std::bernoulli_distribution shouldMutate(gene->frequency);
            if (shouldMutate(rng)) {
                gene->value += noise(rng);
                gene->value = std::clamp(gene->value, gene->minValue, gene->maxValue);
            }
        }
    }
}

} // namespace phenolab
