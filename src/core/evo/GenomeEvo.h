#pragma once

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <nlohmann/json.hpp>

namespace phenolab {

// ============================================================================
// MetaData - Genome identification and lineage
// ============================================================================

struct MetaData {
    std::string id;
    int generation;
    std::vector<std::string> parents;
    std::string description;
    std::string author;
    std::string date;

    MetaData() : generation(0) {}
};

// ============================================================================
// Axes - Body axis definitions
// ============================================================================

struct Vec3 {
    float x, y, z;
    
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    
    float length() const;
    Vec3 normalized() const;
};

struct Axis {
    Vec3 source;      // Origin point (optional, default [0,0,0])
    Vec3 direction;   // Direction vector (will be normalized)
    
    Axis() : source(0, 0, 0), direction(0, 1, 0) {}
};

struct Axes {
    Axis AP;  // Anterior-Posterior
    Axis DV;  // Dorsal-Ventral
    Axis LR;  // Left-Right
};

// ============================================================================
// Morphogens - Diffusible signaling molecules
// ============================================================================

struct MorphogenDef {
    float diffusion;   // Diffusion rate [0.0 - 1.0]
    float decay;       // Decay rate [0.0 - 1.0]
    float production;  // Base production rate [>= 0.0]
    
    MorphogenDef() : diffusion(0.5f), decay(0.02f), production(0.0f) {}
};

// ============================================================================
// Organizers - Morphogen sources and sinks
// ============================================================================

struct Organizer {
    enum class Type { SOURCE, SINK };
    
    Type type;
    std::string morphogen;  // Reference to morphogen name
    Vec3 pos;              // Position in 3D space
    float rate;            // Production/consumption rate
    float radius;          // Spatial extent of influence
    
    Organizer() : type(Type::SOURCE), rate(1.0f), radius(0.3f) {}
};

// ============================================================================
// CellRules - Cell behavior rules
// ============================================================================

struct ProliferationRule {
    std::string morphogen;
    float threshold;
    float rate;
    int maxDivisions;  // Optional, -1 = unlimited
    
    ProliferationRule() : threshold(0.3f), rate(0.05f), maxDivisions(-1) {}
};

struct MorphogenCondition {
    std::string morphogen;
    float min;
    float max;
    
    MorphogenCondition() : min(0.0f), max(1.0f) {}
};

struct DifferentiationRule {
    std::string target;  // Target cell type
    
    // Simple rule: single morphogen
    std::string morphogen;
    float min;
    float max;
    
    // Complex rule: multiple conditions (all must be true)
    std::vector<MorphogenCondition> conditions;
    
    float probability;  // Chance of differentiation [0.0 - 1.0]
    
    DifferentiationRule() : min(0.0f), max(1.0f), probability(1.0f) {}
    
    bool isSimpleRule() const { return !morphogen.empty(); }
    bool isComplexRule() const { return !conditions.empty(); }
};

struct PolarityRule {
    std::string axis;  // "AP", "DV", or "LR"
    float sensitivity; // Alignment strength [0.0 - 1.0]
    std::string morphogenGradient;  // Optional: follow morphogen gradient
    
    PolarityRule() : axis("AP"), sensitivity(0.8f) {}
};

struct CellRules {
    ProliferationRule proliferation;
    std::vector<DifferentiationRule> differentiation;
    PolarityRule polarity;
};

// ============================================================================
// Mechanics - Physical simulation parameters
// ============================================================================

struct Mechanics {
    float restLength;
    float stiffness;
    float damping;
    float repulsionRadius;
    float repulsionStrength;
    Vec3 gravity;
    float maxVelocity;
    float timeStep;
    
    Mechanics() 
        : restLength(0.02f)
        , stiffness(50.0f)
        , damping(0.9f)
        , repulsionRadius(0.015f)
        , repulsionStrength(100.0f)
        , gravity(0, 0, 0)
        , maxVelocity(1.0f)
        , timeStep(0.1f) {}
};

// ============================================================================
// RenderParams - Visualization parameters
// ============================================================================

struct Color {
    float r, g, b;
    
    Color() : r(0.8f), g(0.8f), b(0.8f) {}
    Color(float r_, float g_, float b_) : r(r_), g(g_), b(b_) {}
};

struct MaterialProps {
    float roughness;
    float metallic;
    
    MaterialProps() : roughness(0.8f), metallic(0.0f) {}
};

struct RenderParams {
    float skinThickness;
    int subdivisions;
    std::string algorithm;  // "metaballs" or "convex_hull"
    
    std::map<std::string, Color> colors;  // Cell type -> color
    std::map<std::string, MaterialProps> materials;  // Cell type -> material
    
    RenderParams() 
        : skinThickness(0.02f)
        , subdivisions(12)
        , algorithm("metaballs") {
        // Default stem cell color
        colors["stem"] = Color(0.8f, 0.8f, 0.8f);
    }
};

// ============================================================================
// Development - Simulation control (optional)
// ============================================================================

struct StopConditions {
    int minCells;
    int maxCells;
    bool stabilization;
    float stabilizationThreshold;
    
    StopConditions() 
        : minCells(1)
        , maxCells(1000)
        , stabilization(false)
        , stabilizationThreshold(0.01f) {}
};

struct Development {
    int maxSteps;
    StopConditions stopConditions;
    int initialCells;
    Vec3 initialPosition;
    std::string initialType;
    
    Development() 
        : maxSteps(100)
        , initialCells(1)
        , initialPosition(0, 0, 0)
        , initialType("stem") {}
};

// ============================================================================
// GenomeEvo - Complete genome structure
// ============================================================================

class GenomeEvo {
public:
    MetaData meta;
    Axes axes;
    std::map<std::string, MorphogenDef> morphogens;
    std::vector<Organizer> organizers;
    CellRules cellRules;
    Mechanics mechanics;
    RenderParams render;
    std::optional<Development> development;

    GenomeEvo() = default;

    // Validation
    bool validate(std::string& errorMsg) const;
    std::vector<std::string> getWarnings() const;

    // JSON serialization
    nlohmann::json toJson() const;
    static GenomeEvo fromJson(const nlohmann::json& j);

private:
    bool validateMorphogenReferences(std::string& errorMsg) const;
    bool validateAxisReferences(std::string& errorMsg) const;
    bool validateNumericBounds(std::string& errorMsg) const;
    bool validateCellTypes(std::string& errorMsg) const;
};

} // namespace phenolab
