#include "Embryo.h"
#include <cmath>
#include <algorithm>
#include <iostream>

namespace phenolab {

// ============================================================================
// Constructor and Initialization
// ============================================================================

Embryo::Embryo()
    : currentStep_(0),
      currentTime_(0.0f),
      developmentComplete_(false),
      currentStage_("initialization"),
      paused_(false) {
}

Embryo::Embryo(const GenomeEvo& genome)
    : currentStep_(0),
      currentTime_(0.0f),
      developmentComplete_(false),
      currentStage_("initialization"),
      paused_(false) {
    initialize(genome);
}

void Embryo::initialize(const GenomeEvo& genome) {
    genome_ = genome;
    
    // Clear existing state
    cells_.clear();
    morphogens_.clear();
    currentStep_ = 0;
    currentTime_ = 0.0f;
    developmentComplete_ = false;
    currentStage_ = "initialization";
    paused_ = false;
    
    // Create morphogens from genome
    for (const auto& pair : genome_.morphogens) {
        const std::string& name = pair.first;
        const MorphogenDef& def = pair.second;
        
        morphogens_[name] = std::make_unique<Morphogen>(
            name, def.diffusion, def.decay, def.production
        );
    }
    
    // Create initial cells
    int initCells = genome_.development ? genome_.development->initialCells : 1;
    Vec3 startPos = genome_.development && genome_.development->initialPosition.x != 0.0f ? genome_.development->initialPosition : Vec3(0, 0, 0);
    std::string startType = genome_.development && !genome_.development->initialType.empty() ? genome_.development->initialType : "stem";
    
    if (initCells > 0) {
        for (int i = 0; i < initCells; ++i) {
            // Slight random offset for multiple cells
            Vec3 pos = startPos;
            if (i > 0) {
                float angle = (2.0f * M_PI * i) / initCells;
                float radius = 0.2f;
                pos.x += radius * std::cos(angle);
                pos.z += radius * std::sin(angle);
            }
            
            auto cell = std::make_shared<Cell>(pos, startType);
            cells_.push_back(cell);
        }
    } else {
        // Default: single stem cell at origin
        auto cell = std::make_shared<Cell>(Vec3(0, 0, 0), "stem");
        cells_.push_back(cell);
    }
    
    // Initialize neighborhoods
    updateNeighborhoods();
    
    currentStage_ = "active";
}

// ============================================================================
// Main simulation step
// ============================================================================

void Embryo::step(float deltaTime) {
    if (paused_ || developmentComplete_) {
        return;
    }
    
    // Increment counters at the start for consistent logging
    currentStep_++;
    currentTime_ += deltaTime;
    
    // Apply organizers (morphogen sources/sinks)
    applyOrganizers(deltaTime);
    
    // Diffuse morphogens
    diffuseMorphogens(deltaTime);
    
    // Decay morphogens
    decayMorphogens(deltaTime);
    
    // Update cell receptors with current morphogen concentrations
    updateCellReceptors();
    
    // Apply cell rules (proliferation, differentiation, polarity)
    applyCellRules();
    
    // Apply mechanical forces
    applyMechanics(deltaTime);
    
    // Update neighborhoods
    updateNeighborhoods();
    
    // Check stop conditions
    checkStopConditions();
}

// ============================================================================
// Substep implementations
// ============================================================================

void Embryo::applyOrganizers(float deltaTime) {
    for (const auto& org : genome_.organizers) {
        // Find morphogen
        auto it = morphogens_.find(org.morphogen);
        if (it == morphogens_.end()) {
            continue;
        }
        
        Morphogen* morphogen = it->second.get();
        
        // Apply to all cells within radius
        for (auto& cell : cells_) {
            Vec3 cellPos = cell->getPosition();
            float dx = cellPos.x - org.pos.x;
            float dy = cellPos.y - org.pos.y;
            float dz = cellPos.z - org.pos.z;
            float dist = std::sqrt(dx*dx + dy*dy + dz*dz);
            
            if (dist < org.radius) {
                if (org.type == Organizer::Type::SOURCE) {
                    morphogen->produceAt(cell->getId(), org.rate, deltaTime);
                } else if (org.type == Organizer::Type::SINK) {
                    morphogen->produceAt(cell->getId(), -org.rate, deltaTime);
                }
            }
        }
    }
}

void Embryo::diffuseMorphogens(float deltaTime) {
    for (auto& pair : morphogens_) {
        pair.second->diffuse(cells_, deltaTime);
    }
}

void Embryo::decayMorphogens(float deltaTime) {
    for (auto& pair : morphogens_) {
        pair.second->decay(deltaTime);
    }
}

void Embryo::updateCellReceptors() {
    for (auto& cell : cells_) {
        for (const auto& pair : morphogens_) {
            const std::string& morphogenName = pair.first;
            float concentration = pair.second->getConcentration(cell->getId());
            cell->setMorphogenConcentration(morphogenName, concentration);
        }
    }
}

void Embryo::applyCellRules() {
    std::vector<std::shared_ptr<Cell>> newCells;
    
    // Proliferation
    ProliferationRule* prolifRule = &genome_.cellRules.proliferation;
    if (!prolifRule->morphogen.empty()) {
        for (auto& cell : cells_) {
            if (cell->canDivide(prolifRule)) {
                // Choose division direction (for now, use polarity rule if available)
                Vec3 divisionDir(0, 1, 0); // Default: along AP axis
                
                if (!genome_.cellRules.polarity.axis.empty()) {
                    const PolarityRule& polarity = genome_.cellRules.polarity;
                    if (polarity.axis == "AP") divisionDir = genome_.axes.AP.direction;
                    else if (polarity.axis == "DV") divisionDir = genome_.axes.DV.direction;
                    else if (polarity.axis == "LR") divisionDir = genome_.axes.LR.direction;
                }
                
                auto daughter = cell->divide(divisionDir);
                if (daughter) {
                    newCells.push_back(daughter);
                }
            }
        }
    }
    
    // Add new cells
    for (auto& cell : newCells) {
        cells_.push_back(cell);
    }
    
    // Differentiation
    for (const auto& rule : genome_.cellRules.differentiation) {
        for (auto& cell : cells_) {
            if (cell->shouldDifferentiate(rule)) {
                cell->differentiate(rule.target);
            }
        }
    }
}

void Embryo::applyMechanics(float deltaTime) {
    const auto& mech = genome_.mechanics;
    
    // Apply forces between neighbors
    for (auto& cell : cells_) {
        Vec3 totalForce(0, 0, 0);
        
        const auto& neighbors = cell->getNeighbors();
        for (const auto& neighborWeak : neighbors) {
            if (auto neighbor = neighborWeak.lock()) {
                Vec3 delta(
                    neighbor->getPosition().x - cell->getPosition().x,
                    neighbor->getPosition().y - cell->getPosition().y,
                    neighbor->getPosition().z - cell->getPosition().z
                );
                
                float dist = std::sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
                if (dist < 1e-6f) continue;
                
                // Spring force (Hooke's law)
                float displacement = dist - mech.restLength;
                float forceMagnitude = mech.stiffness * displacement;
                
                Vec3 forceDir(delta.x / dist, delta.y / dist, delta.z / dist);
                Vec3 springForce(
                    forceDir.x * forceMagnitude,
                    forceDir.y * forceMagnitude,
                    forceDir.z * forceMagnitude
                );
                
                totalForce.x += springForce.x;
                totalForce.y += springForce.y;
                totalForce.z += springForce.z;
            }
        }
        
        // Apply damping to velocity
        Vec3 dampingForce(
            -cell->getVelocity().x * mech.damping,
            -cell->getVelocity().y * mech.damping,
            -cell->getVelocity().z * mech.damping
        );
        
        totalForce.x += dampingForce.x;
        totalForce.y += dampingForce.y;
        totalForce.z += dampingForce.z;
        
        // Apply gravity
        totalForce.x += mech.gravity.x;
        totalForce.y += mech.gravity.y;
        totalForce.z += mech.gravity.z;
        
        cell->applyForce(totalForce);
    }
    
    // Update positions
    for (auto& cell : cells_) {
        cell->updatePosition(mech.timeStep);
        cell->incrementAge(deltaTime);
        
        // Clamp velocity
        Vec3 vel = cell->getVelocity();
        float speed = std::sqrt(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
        if (speed > mech.maxVelocity) {
            float scale = mech.maxVelocity / speed;
            cell->setVelocity(Vec3(vel.x * scale, vel.y * scale, vel.z * scale));
        }
    }
}

void Embryo::updateNeighborhoods() {
    // Clear dead neighbors
    for (auto& cell : cells_) {
        cell->clearDeadNeighbors();
    }
    
    // Simple O(n^2) neighborhood update
    // TODO: optimize with spatial hash or octree for large embryos
    float connectionRadius = genome_.mechanics.restLength * 1.5f;
    
    for (size_t i = 0; i < cells_.size(); ++i) {
        for (size_t j = i + 1; j < cells_.size(); ++j) {
            float dist = distance(cells_[i]->getPosition(), cells_[j]->getPosition());
            if (dist < connectionRadius) {
                cells_[i]->addNeighbor(cells_[j]);
                cells_[j]->addNeighbor(cells_[i]);
            }
        }
    }
}

void Embryo::checkStopConditions() {
    // Check max steps
    if (genome_.development && genome_.development->maxSteps > 0 && currentStep_ >= genome_.development->maxSteps) {
        developmentComplete_ = true;
        currentStage_ = "complete";
        return;
    }
    
    // Check stop conditions
    if (genome_.development) {
        const auto& sc = genome_.development->stopConditions;
        
        // Check cell count limits
        if (cells_.size() >= static_cast<size_t>(sc.maxCells)) {
            developmentComplete_ = true;
            currentStage_ = "complete";
            return;
        }
        
        // Check minCells ONLY after significant development (to allow growth from 1 cell)
        // This prevents false positives at the start and gives time for proliferation
        if (currentStep_ > 50 && cells_.size() < static_cast<size_t>(sc.minCells)) {
            // Too few cells after significant development - death condition
            std::cout << "[Embryo] Development failed: only " << cells_.size() 
                      << " cells remaining (< minCells=" << sc.minCells << ")" << std::endl;
            developmentComplete_ = true;
            currentStage_ = "failed";
            return;
        }
    }
}

// ============================================================================
// Accessors
// ============================================================================

Morphogen* Embryo::getMorphogen(const std::string& name) {
    auto it = morphogens_.find(name);
    if (it != morphogens_.end()) {
        return it->second.get();
    }
    return nullptr;
}

// ============================================================================
// Spatial queries
// ============================================================================

std::vector<std::shared_ptr<Cell>> Embryo::getNeighbors(const Cell& cell, float radius) const {
    return getCellsInRadius(cell.getPosition(), radius);
}

std::vector<std::shared_ptr<Cell>> Embryo::getCellsInRadius(const Vec3& position, float radius) const {
    std::vector<std::shared_ptr<Cell>> result;
    
    for (const auto& cell : cells_) {
        float dist = distance(cell->getPosition(), position);
        if (dist <= radius) {
            result.push_back(cell);
        }
    }
    
    return result;
}

// ============================================================================
// Cell management
// ============================================================================

void Embryo::addCell(std::shared_ptr<Cell> cell) {
    cells_.push_back(cell);
}

void Embryo::removeCell(int cellId) {
    cells_.erase(
        std::remove_if(cells_.begin(), cells_.end(),
            [cellId](const std::shared_ptr<Cell>& cell) {
                return cell->getId() == cellId;
            }),
        cells_.end()
    );
}

void Embryo::reset() {
    initialize(genome_);
}

// ============================================================================
// Helper methods
// ============================================================================

float Embryo::distance(const Vec3& a, const Vec3& b) const {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

void Embryo::connectNeighbors(std::shared_ptr<Cell> cell, float connectionRadius) {
    for (auto& other : cells_) {
        if (other->getId() == cell->getId()) continue;
        
        float dist = distance(cell->getPosition(), other->getPosition());
        if (dist < connectionRadius) {
            cell->addNeighbor(other);
            other->addNeighbor(cell);
        }
    }
}

} // namespace phenolab
