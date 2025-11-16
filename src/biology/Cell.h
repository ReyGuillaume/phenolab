#pragma once

#include <string>
#include <map>
#include <vector>
#include <memory>
#include "../core/evo/GenomeEvo.h"

namespace phenolab {

// Forward declarations
class Embryo;

// ============================================================================
// Cell - Represents a single cell in the developing embryo
// ============================================================================

class Cell {
public:
    // Cell type - can be stem or any differentiated type defined in genome
    enum class Type {
        STEM,           // Undifferentiated stem cell
        DIFFERENTIATED  // Differentiated cell (specific type in typeString)
    };

    // Constructors
    Cell();
    Cell(const Vec3& position, const std::string& cellType = "stem");
    
    // Getters
    const Vec3& getPosition() const { return position_; }
    Type getType() const { return type_; }
    const std::string& getTypeString() const { return typeString_; }
    const std::map<std::string, bool>& getGeneticState() const { return geneticState_; }
    const std::map<std::string, float>& getMorphogenReceptors() const { return morphogenReceptors_; }
    const Vec3& getVelocity() const { return velocity_; }
    float getAge() const { return age_; }
    int getId() const { return id_; }
    
    // Setters
    void setPosition(const Vec3& pos) { position_ = pos; }
    void setVelocity(const Vec3& vel) { velocity_ = vel; }
    void setMorphogenConcentration(const std::string& morphogenName, float concentration);
    void setGeneActive(const std::string& geneName, bool active);
    
    // Behavioral queries
    bool canDivide(const ProliferationRule* rule) const;
    bool shouldDifferentiate(const DifferentiationRule& rule) const;
    
    // Actions
    std::shared_ptr<Cell> divide(const Vec3& direction);
    void differentiate(const std::string& newType);
    void applyForce(const Vec3& force);
    void updatePosition(float deltaTime);
    void incrementAge(float deltaTime);
    
    // Neighbor management
    void addNeighbor(std::shared_ptr<Cell> neighbor);
    void removeNeighbor(int neighborId);
    const std::vector<std::weak_ptr<Cell>>& getNeighbors() const { return neighbors_; }
    void clearDeadNeighbors();
    
private:
    static int nextId_;
    
    int id_;
    Vec3 position_;
    Type type_;
    std::string typeString_;  // "stem", "fin_cell", "dorsal_cell", etc.
    
    // Genetic state - which genes are active/inactive
    std::map<std::string, bool> geneticState_;
    
    // Morphogen concentrations this cell senses
    std::map<std::string, float> morphogenReceptors_;
    
    // Mechanical properties
    Vec3 velocity_;
    Vec3 accumulatedForce_;
    float age_;  // Time since creation
    
    // Spatial relationships
    std::vector<std::weak_ptr<Cell>> neighbors_;
};

} // namespace phenolab
