#pragma once

#include "GenomeEvo.h"
#include "Embryo.h"
#include "../Phenotype.h"
#include <memory>
#include <string>
#include <vector>
#include <functional>

namespace phenolab {

using Phenotype = PhenoLab::Phenotype;
using PhenoVec3 = PhenoLab::Vec3;
using PhenoColor = PhenoLab::Color;

/**
 * @brief Development stage snapshot for logging
 */
struct DevelopmentSnapshot {
    int step;
    float time;
    int cellCount;
    std::string stage;
    std::map<std::string, float> avgMorphogenConcentrations;
    
    DevelopmentSnapshot(int s = 0, float t = 0.0f, int count = 0, const std::string& st = "")
        : step(s), time(t), cellCount(count), stage(st) {}
};

/**
 * @brief Development error types
 */
enum class DevelopmentError {
    NONE,
    TOO_FEW_CELLS,      // Cell count fell below minimum threshold
    TOO_MANY_CELLS,     // Cell count exceeded maximum limit
    INFINITE_LOOP,      // Development not progressing (stuck)
    INSTABILITY,        // Cells moving too fast or exploding
    GENOME_INVALID      // Genome validation failed
};

/**
 * @brief Result of development process
 */
struct DevelopmentResult {
    bool success;
    DevelopmentError error;
    std::string errorMessage;
    Phenotype phenotype;
    std::vector<DevelopmentSnapshot> history;
    int finalStep;
    float finalTime;
    int finalCellCount;
    
    DevelopmentResult() : success(false), error(DevelopmentError::NONE), finalStep(0), finalTime(0.0f), finalCellCount(0) {}
};

/**
 * @brief Main development engine that orchestrates embryonic development
 * 
 * Takes a GenomeEvo and simulates the complete development process:
 * - Initializes an Embryo from the genome
 * - Runs simulation steps (morphogen diffusion, cell rules, mechanics)
 * - Monitors for errors and stop conditions
 * - Converts final embryo to Phenotype
 * - Records development history for debugging
 */
class DeveloperEvo {
public:
    /**
     * @brief Callback function for development progress updates
     * @param currentStep Current simulation step
     * @param cellCount Current number of cells
     * @param isComplete True if development is finished
     */
    using ProgressCallback = std::function<void(int currentStep, int cellCount, bool isComplete)>;
    
    /**
     * @brief Construct developer with a genome
     * @param genome The genetic specification for development
     */
    explicit DeveloperEvo(const GenomeEvo& genome);
    
    /**
     * @brief Run complete development simulation
     * @param maxSteps Maximum number of simulation steps (default: 100)
     * @param deltaTime Time step for each simulation step (default: 1.0f)
     * @param progressCallback Optional callback for progress updates (called every step)
     * @return Development result containing success status, Phenotype, and history
     */
    DevelopmentResult develop(int maxSteps = 100, float deltaTime = 1.0f, ProgressCallback progressCallback = nullptr);
    
    /**
     * @brief Run a single development step (for interactive debugging)
     * @param deltaTime Time step duration
     * @return True if development can continue, false if complete or error
     */
    bool step(float deltaTime = 1.0f);
    
    /**
     * @brief Check if development is complete
     */
    bool isComplete() const;
    
    /**
     * @brief Get current embryo (for inspection/debugging)
     */
    const Embryo& getEmbryo() const { return embryo_; }
    
    /**
     * @brief Get current development step
     */
    int getCurrentStep() const { return currentStep_; }
    
    /**
     * @brief Get development history snapshots
     */
    const std::vector<DevelopmentSnapshot>& getHistory() const { return history_; }
    
    /**
     * @brief Reset development to initial state
     */
    void reset();
    
private:
    GenomeEvo genome_;
    Embryo embryo_;
    int currentStep_;
    float currentTime_;
    bool complete_;
    DevelopmentError lastError_;
    std::string lastErrorMessage_;
    std::vector<DevelopmentSnapshot> history_;
    
    // Logging settings
    bool enableLogging_;
    int logInterval_;  // Record snapshot every N steps
    
    // Error detection thresholds
    static constexpr int MIN_CELLS_THRESHOLD = 0;
    static constexpr int MAX_CELLS_THRESHOLD = 100000;
    static constexpr float MAX_VELOCITY = 1000.0f;
    static constexpr int STUCK_DETECTION_WINDOW = 50; // Steps to detect stuck simulation
    
    /**
     * @brief Check for aberrant development conditions
     * @return Error type, or NONE if okay
     */
    DevelopmentError detectErrors();
    
    /**
     * @brief Record current state snapshot
     */
    void recordSnapshot();
    
    /**
     * @brief Convert final embryo to phenotype
     * @return Phenotype representing the developed organism
     */
    Phenotype convertToPhenotype();
    
    /**
     * @brief Calculate average morphogen concentrations
     */
    std::map<std::string, float> calculateAvgMorphogenConcentrations();
    
    /**
     * @brief Check if simulation is stuck (not progressing)
     */
    bool isStuck() const;
};

} // namespace phenolab
