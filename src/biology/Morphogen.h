#pragma once

#include <string>
#include <map>
#include <memory>
#include <vector>
#include "Cell.h"

namespace phenolab {

// ============================================================================
// Morphogen - Represents a diffusible signaling molecule
// ============================================================================

class Morphogen {
public:
    // Constructor
    Morphogen(const std::string& name, float diffusion, float decay, float production);
    
    // Getters
    const std::string& getName() const { return name_; }
    float getDiffusion() const { return diffusion_; }
    float getDecay() const { return decay_; }
    float getProduction() const { return production_; }
    
    // Get concentration at a specific cell
    float getConcentration(int cellId) const;
    
    // Set concentration at a specific cell
    void setConcentration(int cellId, float concentration);
    
    // Simulation methods
    void diffuse(const std::vector<std::shared_ptr<Cell>>& cells, float deltaTime);
    void decay(float deltaTime);
    void produceAt(int cellId, float rate, float deltaTime);
    
    // Clear all concentrations
    void clear();
    
private:
    std::string name_;
    float diffusion_;   // Diffusion rate (0-1)
    float decay_;       // Decay rate (0-1)
    float production_;  // Base production rate
    
    // Map from cell ID to concentration
    std::map<int, float> concentrations_;
    
    // Helper to compute distance between cells
    float distance(const Vec3& a, const Vec3& b) const;
};

} // namespace phenolab
