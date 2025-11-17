#include "Morphogen.h"
#include <cmath>
#include <algorithm>

namespace phenolab {

// ============================================================================
// Constructor
// ============================================================================

Morphogen::Morphogen(const std::string& name, float diffusion, float decay, float production)
    : name_(name),
      diffusion_(diffusion),
      decay_(decay),
      production_(production) {
}

// ============================================================================
// Concentration access
// ============================================================================

float Morphogen::getConcentration(int cellId) const {
    auto it = concentrations_.find(cellId);
    if (it != concentrations_.end()) {
        return it->second;
    }
    return 0.0f;
}

void Morphogen::setConcentration(int cellId, float concentration) {
    concentrations_[cellId] = std::max(0.0f, concentration);
}

// ============================================================================
// Simulation methods
// ============================================================================

void Morphogen::diffuse(const std::vector<std::shared_ptr<Cell>>& cells, float deltaTime) {
    if (cells.empty()) return;
    
    // Create a temporary map for new concentrations
    std::map<int, float> newConcentrations = concentrations_;
    
    // For each cell, compute diffusion from neighbors
    for (const auto& cell : cells) {
        int cellId = cell->getId();
        float currentConc = getConcentration(cellId);
        
        // Get neighbors
        const auto& neighbors = cell->getNeighbors();
        if (neighbors.empty()) continue;
        
        float totalFlux = 0.0f;
        int validNeighbors = 0;
        
        for (const auto& neighborWeak : neighbors) {
            if (auto neighbor = neighborWeak.lock()) {
                int neighborId = neighbor->getId();
                float neighborConc = getConcentration(neighborId);
                
                // Flux is proportional to concentration difference
                float flux = (neighborConc - currentConc) * this->diffusion_ * deltaTime;
                totalFlux += flux;
                validNeighbors++;
            }
        }
        
        // Update concentration
        if (validNeighbors > 0) {
            float newConc = currentConc + totalFlux;
            newConcentrations[cellId] = std::max(0.0f, newConc);
        }
    }
    
    // Apply new concentrations
    this->concentrations_ = newConcentrations;
}

void Morphogen::decay(float deltaTime) {
    // Apply exponential decay to all concentrations
    for (auto& pair : this->concentrations_) {
        float& conc = pair.second;
        conc *= std::exp(-this->decay_ * deltaTime);
        
        // Clamp to zero if very small
        if (conc < 1e-6f) {
            conc = 0.0f;
        }
    }
}

void Morphogen::produceAt(int cellId, float rate, float deltaTime) {
    float currentConc = getConcentration(cellId);
    float newConc = currentConc + rate * deltaTime;
    
    // 🔥 CRITICAL: Clamp to prevent numerical explosion
    // Morphogen concentrations should stay in reasonable range [0, 1000]
    const float MAX_CONCENTRATION = 1000.0f;
    newConc = std::min(newConc, MAX_CONCENTRATION);
    
    setConcentration(cellId, newConc);
}

void Morphogen::clear() {
    concentrations_.clear();
}

// ============================================================================
// Helper methods
// ============================================================================

float Morphogen::distance(const Vec3& a, const Vec3& b) const {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

} // namespace phenolab
