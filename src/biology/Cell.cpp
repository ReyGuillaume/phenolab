#include "Cell.h"
#include <cmath>
#include <iostream>

namespace phenolab {

// Initialize static ID counter
int Cell::nextId_ = 0;

// ============================================================================
// Constructors
// ============================================================================

Cell::Cell()
    : id_(nextId_++),
      position_(0, 0, 0),
      type_(Type::STEM),
      typeString_("stem"),
      velocity_(0, 0, 0),
      accumulatedForce_(0, 0, 0),
      age_(0.0f) {
}

Cell::Cell(const Vec3& position, const std::string& cellType)
    : id_(nextId_++),
      position_(position),
      type_(cellType == "stem" ? Type::STEM : Type::DIFFERENTIATED),
      typeString_(cellType),
      velocity_(0, 0, 0),
      accumulatedForce_(0, 0, 0),
      age_(0.0f) {
}

// ============================================================================
// Morphogen and genetic state management
// ============================================================================

void Cell::setMorphogenConcentration(const std::string& morphogenName, float concentration) {
    morphogenReceptors_[morphogenName] = concentration;
}

void Cell::setGeneActive(const std::string& geneName, bool active) {
    geneticState_[geneName] = active;
}

// ============================================================================
// Behavioral queries
// ============================================================================

bool Cell::canDivide(const ProliferationRule* rule) const {
    if (!rule) return false;
    
    // Check if we have the required morphogen
    auto it = morphogenReceptors_.find(rule->morphogen);
    if (it == morphogenReceptors_.end()) {
        return false;
    }
    
    float concentration = it->second;
    
    // Check threshold
    if (concentration < rule->threshold) {
        return false;
    }
    
    return true;
}

bool Cell::shouldDifferentiate(const DifferentiationRule& rule) const {
    // Already differentiated to target type
    if (typeString_ == rule.target) {
        return false;
    }
    
    // Check if simple or complex rule
    if (rule.isSimpleRule()) {
        // Simple rule: single morphogen threshold
        auto it = morphogenReceptors_.find(rule.morphogen);
        if (it == morphogenReceptors_.end()) {
            return false;
        }
        
        float concentration = it->second;
        return (concentration >= rule.min && concentration <= rule.max);
    } else if (rule.isComplexRule()) {
        // Complex rule: evaluate all conditions
        for (const auto& condition : rule.conditions) {
            auto it = morphogenReceptors_.find(condition.morphogen);
            if (it == morphogenReceptors_.end()) {
                return false;
            }
            float concentration = it->second;
            if (concentration < condition.min || concentration > condition.max) {
                return false;
            }
        }
        return true;
    }
    
    return false;
}

void Cell::differentiate(const std::string& newType) {
    type_ = Type::DIFFERENTIATED;
    typeString_ = newType;
    
    // Could also modify genetic state here
    geneticState_[newType] = true;
}

// ============================================================================
// Actions
// ============================================================================

std::shared_ptr<Cell> Cell::divide(const Vec3& direction) {
    // Create daughter cell at slightly offset position
    Vec3 offset = direction.normalized();
    float offsetDistance = 0.1f; // Small offset
    
    Vec3 daughterPos(
        position_.x + offset.x * offsetDistance,
        position_.y + offset.y * offsetDistance,
        position_.z + offset.z * offsetDistance
    );
    
    auto daughter = std::make_shared<Cell>(daughterPos, typeString_);
    
    // Inherit genetic state and morphogen receptors
    daughter->geneticState_ = this->geneticState_;
    daughter->morphogenReceptors_ = this->morphogenReceptors_;
    
    // Both cells are neighbors
    this->addNeighbor(daughter);
    daughter->addNeighbor(std::shared_ptr<Cell>(this, [](Cell*){})); // Non-owning
    
    return daughter;
}

void Cell::applyForce(const Vec3& force) {
    accumulatedForce_.x += force.x;
    accumulatedForce_.y += force.y;
    accumulatedForce_.z += force.z;
}

void Cell::updatePosition(float deltaTime) {
    // Simple Euler integration
    // velocity += force * deltaTime (assuming unit mass)
    velocity_.x += accumulatedForce_.x * deltaTime;
    velocity_.y += accumulatedForce_.y * deltaTime;
    velocity_.z += accumulatedForce_.z * deltaTime;
    
    // Update position
    position_.x += velocity_.x * deltaTime;
    position_.y += velocity_.y * deltaTime;
    position_.z += velocity_.z * deltaTime;
    
    // Reset accumulated force for next step
    accumulatedForce_ = Vec3(0, 0, 0);
}

void Cell::incrementAge(float deltaTime) {
    age_ += deltaTime;
}

// ============================================================================
// Neighbor management
// ============================================================================

void Cell::addNeighbor(std::shared_ptr<Cell> neighbor) {
    // Check if already in list
    for (const auto& n : neighbors_) {
        if (auto locked = n.lock()) {
            if (locked->getId() == neighbor->getId()) {
                return; // Already a neighbor
            }
        }
    }
    neighbors_.push_back(neighbor);
}

void Cell::removeNeighbor(int neighborId) {
    neighbors_.erase(
        std::remove_if(neighbors_.begin(), neighbors_.end(),
            [neighborId](const std::weak_ptr<Cell>& n) {
                if (auto locked = n.lock()) {
                    return locked->getId() == neighborId;
                }
                return true; // Remove expired weak_ptrs
            }),
        neighbors_.end()
    );
}

void Cell::clearDeadNeighbors() {
    neighbors_.erase(
        std::remove_if(neighbors_.begin(), neighbors_.end(),
            [](const std::weak_ptr<Cell>& n) {
                return n.expired();
            }),
        neighbors_.end()
    );
}

} // namespace phenolab
