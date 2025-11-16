#pragma once

#include <vector>
#include <map>
#include <memory>
#include <string>
#include "../../biology/Cell.h"
#include "../../biology/Morphogen.h"
#include "GenomeEvo.h"

namespace phenolab {

// ============================================================================
// Embryo - Container for developing organism
// ============================================================================

class Embryo {
public:
    // Constructor
    Embryo();
    explicit Embryo(const GenomeEvo& genome);
    
    // Initialization
    void initialize(const GenomeEvo& genome);
    
    // Main simulation step
    void step(float deltaTime = 1.0f);
    
    // Getters
    const std::vector<std::shared_ptr<Cell>>& getCells() const { return cells_; }
    int getCellCount() const { return cells_.size(); }
    int getCurrentStep() const { return currentStep_; }
    float getCurrentTime() const { return currentTime_; }
    bool isComplete() const { return developmentComplete_; }
    const std::string& getCurrentStage() const { return currentStage_; }
    
    // Morphogen access
    Morphogen* getMorphogen(const std::string& name);
    const std::map<std::string, std::unique_ptr<Morphogen>>& getMorphogens() const { return morphogens_; }
    
    // Spatial queries
    std::vector<std::shared_ptr<Cell>> getNeighbors(const Cell& cell, float radius) const;
    std::vector<std::shared_ptr<Cell>> getCellsInRadius(const Vec3& position, float radius) const;
    
    // Add/remove cells
    void addCell(std::shared_ptr<Cell> cell);
    void removeCell(int cellId);
    
    // Development control
    void reset();
    void pause() { paused_ = true; }
    void resume() { paused_ = false; }
    bool isPaused() const { return paused_; }
    
private:
    // Cell container
    std::vector<std::shared_ptr<Cell>> cells_;
    
    // Morphogens
    std::map<std::string, std::unique_ptr<Morphogen>> morphogens_;
    
    // Genome reference
    GenomeEvo genome_;
    
    // Development state
    int currentStep_;
    float currentTime_;
    bool developmentComplete_;
    std::string currentStage_;
    bool paused_;
    
    // Simulation substeps
    void applyOrganizers(float deltaTime);
    void diffuseMorphogens(float deltaTime);
    void decayMorphogens(float deltaTime);
    void updateCellReceptors();
    void applyCellRules();
    void applyMechanics(float deltaTime);
    void updateNeighborhoods();
    void checkStopConditions();
    
    // Helper methods
    float distance(const Vec3& a, const Vec3& b) const;
    void connectNeighbors(std::shared_ptr<Cell> cell, float connectionRadius);
};

} // namespace phenolab
