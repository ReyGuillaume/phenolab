// Gene.cpp - Implementation Phase 1.1
#include "biology/Gene.h"

namespace phenolab {

void Gene::mutate(std::mt19937 &rng) {
    std::bernoulli_distribution shouldMutate(frequency);
    
    if (shouldMutate(rng)) {
        std::normal_distribution<float> noise(0.0f, mutability);
        value += noise(rng);
        value = std::clamp(value, minValue, maxValue);
    }
}

} // namespace phenolab
