#include "DeveloperEvo.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <iostream>

namespace phenolab {

DeveloperEvo::DeveloperEvo(const GenomeEvo& genome)
    : genome_(genome)
    , embryo_(genome)
    , currentStep_(0)
    , currentTime_(0.0f)
    , complete_(false)
    , lastError_(DevelopmentError::NONE)
    , enableLogging_(true)
    , logInterval_(10)
{
    // Validate genome before starting
    // TODO: Add genome validation when GenomeEvo has validate() method
    
    // Record initial state
    if (enableLogging_) {
        recordSnapshot();
    }
}

DevelopmentResult DeveloperEvo::develop(int maxSteps, float deltaTime, ProgressCallback progressCallback) {
    DevelopmentResult result;
    result.success = false;
    result.error = DevelopmentError::NONE;
    
    // Reset to initial state
    reset();
    
    // Notify initial state
    if (progressCallback) {
        progressCallback(0, embryo_.getCellCount(), false);
    }
    
    // Main development loop
    int iterations = 0;
    while (currentStep_ < maxSteps && !complete_) {
        iterations++;
        
        // Run one simulation step
        if (!step(deltaTime)) {
            // Error occurred or development complete
            break;
        }
        
        // Notify progress after each step
        if (progressCallback) {
            progressCallback(currentStep_, embryo_.getCellCount(), complete_);
        }
        
        // Safety: prevent infinite loops
        if (iterations > maxSteps + 10) {
            std::cout << "[DeveloperEvo] ERROR: Too many iterations, breaking!" << std::endl;
            break;
        }
    }
    
    std::cout << "[DeveloperEvo] Development finished: " << iterations << " steps, " 
              << embryo_.getCellCount() << " cells" << std::endl;
    
    // Check final state
    if (lastError_ != DevelopmentError::NONE) {
        result.success = false;
        result.error = lastError_;
        result.errorMessage = lastErrorMessage_;
    } else if (embryo_.isComplete()) {
        result.success = true;
        result.phenotype = convertToPhenotype();
    } else if (currentStep_ >= maxSteps) {
        // Hit max steps without completing - consider this success
        result.success = true;
        result.phenotype = convertToPhenotype();
    }
    
    // Copy history and final stats
    result.history = history_;
    result.finalStep = currentStep_;
    result.finalTime = currentTime_;
    result.finalCellCount = embryo_.getCellCount();
    
    return result;
}

bool DeveloperEvo::step(float deltaTime) {
    if (complete_) {
        return false;
    }
    
    // Check for errors before stepping
    DevelopmentError error = detectErrors();
    if (error != DevelopmentError::NONE) {
        complete_ = true;
        lastError_ = error;
        return false;
    }
    
    // Run embryo simulation step
    embryo_.step(deltaTime);
    
    currentStep_++;
    currentTime_ += deltaTime;
    
    // Record snapshot at intervals
    if (enableLogging_ && (currentStep_ % logInterval_ == 0)) {
        recordSnapshot();
    }
    
    // Check if development is complete
    if (embryo_.isComplete()) {
        complete_ = true;
        if (enableLogging_) {
            recordSnapshot(); // Record final state
        }
        return false;
    }
    
    // Check for errors after stepping
    error = detectErrors();
    if (error != DevelopmentError::NONE) {
        complete_ = true;
        lastError_ = error;
        return false;
    }
    
    return true;
}

bool DeveloperEvo::isComplete() const {
    return complete_ || embryo_.isComplete();
}

void DeveloperEvo::reset() {
    embryo_ = Embryo(genome_);
    currentStep_ = 0;
    currentTime_ = 0.0f;
    complete_ = false;
    lastError_ = DevelopmentError::NONE;
    lastErrorMessage_.clear();
    history_.clear();
    
    // Record initial state
    if (enableLogging_) {
        recordSnapshot();
    }
}

DevelopmentError DeveloperEvo::detectErrors() {
    int cellCount = embryo_.getCellCount();
    
    // Check cell count bounds
    if (cellCount < MIN_CELLS_THRESHOLD) {
        lastErrorMessage_ = "Development failed: all cells died (count = " + std::to_string(cellCount) + ")";
        return DevelopmentError::TOO_FEW_CELLS;
    }
    
    if (cellCount > MAX_CELLS_THRESHOLD) {
        lastErrorMessage_ = "Development failed: cell count exceeded limit (" + std::to_string(cellCount) + " > " + std::to_string(MAX_CELLS_THRESHOLD) + ")";
        return DevelopmentError::TOO_MANY_CELLS;
    }
    
    // Check for instability (cells moving too fast)
    const auto& cells = embryo_.getCells();
    for (const auto& cell : cells) {
        Vec3 velocity = cell->getVelocity();
        float speed = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
        if (speed > MAX_VELOCITY) {
            lastErrorMessage_ = "Development failed: instability detected (cell velocity = " + std::to_string(speed) + " > " + std::to_string(MAX_VELOCITY) + ")";
            return DevelopmentError::INSTABILITY;
        }
    }
    
    // Check if stuck (not progressing)
    if (isStuck()) {
        lastErrorMessage_ = "Development failed: simulation appears stuck (no progress in " + std::to_string(STUCK_DETECTION_WINDOW) + " steps)";
        return DevelopmentError::INFINITE_LOOP;
    }
    
    return DevelopmentError::NONE;
}

void DeveloperEvo::recordSnapshot() {
    DevelopmentSnapshot snapshot;
    snapshot.step = currentStep_;
    snapshot.time = currentTime_;
    snapshot.cellCount = embryo_.getCellCount();
    snapshot.stage = embryo_.getCurrentStage();
    snapshot.avgMorphogenConcentrations = calculateAvgMorphogenConcentrations();
    
    history_.push_back(snapshot);
}

Phenotype DeveloperEvo::convertToPhenotype() {
    Phenotype phenotype;
    
    // Get all cells from embryo
    const auto& cells = embryo_.getCells();
    
    if (cells.empty()) {
        return phenotype; // Empty phenotype
    }
    
    // For now, create a simple representation:
    // Each cell becomes a vertex, and we'll create a basic mesh
    // This is a placeholder - Phase 2.4 will implement proper mesh generation
    
    std::vector<PhenoVec3> vertices;
    std::vector<PhenoVec3> normals;
    std::vector<PhenoColor> colors;
    std::vector<uint32_t> indices;
    
    // Add vertices from cell positions
    for (const auto& cell : cells) {
        Vec3 pos = cell->getPosition();
        vertices.push_back(PhenoVec3{pos.x, pos.y, pos.z});
        
        // Default normal (up)
        normals.push_back(PhenoVec3{0, 1, 0});
        
        // Assign color based on cell type
        // Stem cells: blue, Differentiated cells: varying colors
        if (cell->getType() == Cell::Type::STEM) {
            colors.push_back(PhenoColor{0.3f, 0.3f, 1.0f}); // Blue
        } else {
            // Use a hash of the type string to generate a color
            std::string typeStr = cell->getTypeString();
            float hue = (float)(std::hash<std::string>{}(typeStr) % 360) / 360.0f;
            // Simple HSV to RGB conversion (V=1, S=0.8)
            float r = std::abs(hue * 6.0f - 3.0f) - 1.0f;
            float g = 2.0f - std::abs(hue * 6.0f - 2.0f);
            float b = 2.0f - std::abs(hue * 6.0f - 4.0f);
            r = std::clamp(r, 0.0f, 1.0f);
            g = std::clamp(g, 0.0f, 1.0f);
            b = std::clamp(b, 0.0f, 1.0f);
            colors.push_back(PhenoColor{r * 0.8f + 0.2f, g * 0.8f + 0.2f, b * 0.8f + 0.2f});
        }
    }
    
    // Create a simple mesh with triangles between nearby cells
    // This is very basic - Phase 2.4 will have proper skinning
    if (cells.size() >= 3) {
        // Create some basic triangles between nearby cells
        for (size_t i = 0; i < std::min(cells.size(), size_t(20)); i += 3) {
            if (i + 2 < cells.size()) {
                indices.push_back(i);
                indices.push_back(i + 1);
                indices.push_back(i + 2);
            }
        }
    }
    
    // Add mesh to phenotype
    phenotype.addMesh(vertices, normals, colors, indices);
    
    return phenotype;
}

std::map<std::string, float> DeveloperEvo::calculateAvgMorphogenConcentrations() {
    std::map<std::string, float> avgConcentrations;
    
    const auto& cells = embryo_.getCells();
    if (cells.empty()) {
        return avgConcentrations;
    }
    
    // Get all morphogen names from genome
    for (const auto& pair : genome_.morphogens) {
        const std::string& morphogenName = pair.first;
        
        // Calculate average concentration across all cells
        float total = 0.0f;
        for (const auto& cell : cells) {
            const auto& receptors = cell->getMorphogenReceptors();
            auto it = receptors.find(morphogenName);
            if (it != receptors.end()) {
                total += it->second;
            }
        }
        
        avgConcentrations[morphogenName] = total / cells.size();
    }
    
    return avgConcentrations;
}

bool DeveloperEvo::isStuck() const {
    // Need at least STUCK_DETECTION_WINDOW snapshots to detect stuck
    if (history_.size() < STUCK_DETECTION_WINDOW) {
        return false;
    }
    
    // Check if cell count has been constant for the window
    int recentCount = history_.back().cellCount;
    int windowStart = history_.size() - STUCK_DETECTION_WINDOW;
    
    for (size_t i = windowStart; i < history_.size(); ++i) {
        if (history_[i].cellCount != recentCount) {
            return false; // Count changed, not stuck
        }
    }
    
    // Cell count hasn't changed in a while
    // Also check if we're not at a natural stopping point
    if (recentCount > 0 && !embryo_.isComplete()) {
        return true;
    }
    
    return false;
}

} // namespace phenolab
