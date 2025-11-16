#include <gtest/gtest.h>
#include "core/evo/GenomeEvo.h"
#include <nlohmann/json.hpp>

using namespace phenolab;
using json = nlohmann::json;

// Helper to create a test genome
GenomeEvo createTestGenome() {
    GenomeEvo genome;
    
    genome.meta.id = "test_serialization";
    genome.meta.generation = 5;
    genome.meta.parents = {"parent1", "parent2"};
    genome.meta.description = "Test genome for serialization";
    genome.meta.author = "Test Author";
    genome.meta.date = "2025-11-16";
    
    genome.axes.AP.source = Vec3(0.0f, 0.0f, 0.0f);
    genome.axes.AP.direction = Vec3(0.0f, 1.0f, 0.0f);
    genome.axes.DV.direction = Vec3(0.0f, 0.0f, 1.0f);
    genome.axes.LR.direction = Vec3(1.0f, 0.0f, 0.0f);
    
    MorphogenDef morphA;
    morphA.diffusion = 0.8f;
    morphA.decay = 0.01f;
    morphA.production = 0.0f;
    genome.morphogens["A"] = morphA;
    
    MorphogenDef morphB;
    morphB.diffusion = 0.2f;
    morphB.decay = 0.05f;
    morphB.production = 0.0f;
    genome.morphogens["B"] = morphB;
    
    Organizer org1;
    org1.type = Organizer::Type::SOURCE;
    org1.morphogen = "A";
    org1.pos = Vec3(0.0f, 0.5f, 0.0f);
    org1.rate = 1.0f;
    org1.radius = 0.3f;
    genome.organizers.push_back(org1);
    
    Organizer org2;
    org2.type = Organizer::Type::SINK;
    org2.morphogen = "B";
    org2.pos = Vec3(0.0f, -0.5f, 0.0f);
    org2.rate = 0.5f;
    org2.radius = 0.2f;
    genome.organizers.push_back(org2);
    
    genome.cellRules.proliferation.morphogen = "A";
    genome.cellRules.proliferation.threshold = 0.3f;
    genome.cellRules.proliferation.rate = 0.05f;
    genome.cellRules.proliferation.maxDivisions = 8;
    
    DifferentiationRule rule1;
    rule1.target = "fin_cell";
    rule1.morphogen = "B";
    rule1.min = 0.5f;
    rule1.max = 1.0f;
    rule1.probability = 0.8f;
    genome.cellRules.differentiation.push_back(rule1);
    
    DifferentiationRule rule2;
    rule2.target = "head_cell";
    MorphogenCondition cond1;
    cond1.morphogen = "A";
    cond1.min = 0.6f;
    cond1.max = 1.0f;
    rule2.conditions.push_back(cond1);
    MorphogenCondition cond2;
    cond2.morphogen = "B";
    cond2.min = 0.0f;
    cond2.max = 0.2f;
    rule2.conditions.push_back(cond2);
    rule2.probability = 0.9f;
    genome.cellRules.differentiation.push_back(rule2);
    
    genome.cellRules.polarity.axis = "AP";
    genome.cellRules.polarity.sensitivity = 0.8f;
    genome.cellRules.polarity.morphogenGradient = "A";
    
    genome.mechanics.restLength = 0.02f;
    genome.mechanics.stiffness = 50.0f;
    genome.mechanics.damping = 0.9f;
    genome.mechanics.repulsionRadius = 0.015f;
    genome.mechanics.repulsionStrength = 100.0f;
    genome.mechanics.gravity = Vec3(0.0f, -0.01f, 0.0f);
    genome.mechanics.maxVelocity = 0.1f;
    genome.mechanics.timeStep = 0.1f;
    
    genome.render.skinThickness = 0.02f;
    genome.render.subdivisions = 12;
    genome.render.algorithm = "metaballs";
    genome.render.colors["stem"] = Color(0.8f, 0.8f, 0.8f);
    genome.render.colors["fin_cell"] = Color(0.3f, 0.6f, 0.9f);
    genome.render.colors["head_cell"] = Color(0.9f, 0.5f, 0.2f);
    
    MaterialProps mat1;
    mat1.roughness = 0.8f;
    mat1.metallic = 0.0f;
    genome.render.materials["stem"] = mat1;
    
    Development dev;
    dev.maxSteps = 100;
    dev.stopConditions.minCells = 10;
    dev.stopConditions.maxCells = 1000;
    dev.stopConditions.stabilization = true;
    dev.stopConditions.stabilizationThreshold = 0.01f;
    dev.initialCells = 1;
    dev.initialPosition = Vec3(0.0f, 0.0f, 0.0f);
    dev.initialType = "stem";
    genome.development = dev;
    
    return genome;
}

// Test: toJson produces valid JSON
TEST(GenomeEvoSerialization, ToJsonProducesValidJson) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    EXPECT_TRUE(j.is_object());
    EXPECT_TRUE(j.contains("meta"));
    EXPECT_TRUE(j.contains("axes"));
    EXPECT_TRUE(j.contains("morphogens"));
    EXPECT_TRUE(j.contains("organizers"));
    EXPECT_TRUE(j.contains("cellRules"));
    EXPECT_TRUE(j.contains("mechanics"));
    EXPECT_TRUE(j.contains("render"));
    EXPECT_TRUE(j.contains("development"));
}

// Test: Meta serialization
TEST(GenomeEvoSerialization, MetaSerialization) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    EXPECT_EQ(j["meta"]["id"], "test_serialization");
    EXPECT_EQ(j["meta"]["generation"], 5);
    EXPECT_EQ(j["meta"]["parents"].size(), 2);
    EXPECT_EQ(j["meta"]["description"], "Test genome for serialization");
}

// Test: Morphogens serialization
TEST(GenomeEvoSerialization, MorphogensSerialization) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    EXPECT_TRUE(j["morphogens"].contains("A"));
    EXPECT_TRUE(j["morphogens"].contains("B"));
    EXPECT_FLOAT_EQ(j["morphogens"]["A"]["diffusion"], 0.8f);
    EXPECT_FLOAT_EQ(j["morphogens"]["B"]["decay"], 0.05f);
}

// Test: Organizers serialization
TEST(GenomeEvoSerialization, OrganizersSerialization) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    EXPECT_EQ(j["organizers"].size(), 2);
    EXPECT_EQ(j["organizers"][0]["type"], "source");
    EXPECT_EQ(j["organizers"][1]["type"], "sink");
    EXPECT_EQ(j["organizers"][0]["morphogen"], "A");
}

// Test: CellRules serialization
TEST(GenomeEvoSerialization, CellRulesSerialization) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    EXPECT_EQ(j["cellRules"]["proliferation"]["morphogen"], "A");
    EXPECT_EQ(j["cellRules"]["differentiation"].size(), 2);
    EXPECT_EQ(j["cellRules"]["polarity"]["axis"], "AP");
}

// Test: Round-trip serialization (toJson -> fromJson)
TEST(GenomeEvoSerialization, RoundTripComplete) {
    GenomeEvo original = createTestGenome();
    json j = original.toJson();
    GenomeEvo restored = GenomeEvo::fromJson(j);
    
    // Meta
    EXPECT_EQ(restored.meta.id, original.meta.id);
    EXPECT_EQ(restored.meta.generation, original.meta.generation);
    EXPECT_EQ(restored.meta.parents.size(), original.meta.parents.size());
    
    // Morphogens
    EXPECT_EQ(restored.morphogens.size(), original.morphogens.size());
    EXPECT_FLOAT_EQ(restored.morphogens["A"].diffusion, original.morphogens["A"].diffusion);
    
    // Organizers
    EXPECT_EQ(restored.organizers.size(), original.organizers.size());
    EXPECT_EQ(restored.organizers[0].type, original.organizers[0].type);
    
    // Cell Rules
    EXPECT_EQ(restored.cellRules.proliferation.morphogen, original.cellRules.proliferation.morphogen);
    EXPECT_EQ(restored.cellRules.differentiation.size(), original.cellRules.differentiation.size());
    
    // Mechanics
    EXPECT_FLOAT_EQ(restored.mechanics.restLength, original.mechanics.restLength);
    
    // Render
    EXPECT_EQ(restored.render.colors.size(), original.render.colors.size());
    
    // Development
    EXPECT_TRUE(restored.development.has_value());
    EXPECT_EQ(restored.development->maxSteps, original.development->maxSteps);
}

// Test: fromJson with minimal JSON
TEST(GenomeEvoSerialization, FromJsonMinimal) {
    json j = {
        {"meta", {{"id", "minimal"}, {"generation", 0}}},
        {"axes", {
            {"AP", {{"direction", {0, 1, 0}}}},
            {"DV", {{"direction", {0, 0, 1}}}},
            {"LR", {{"direction", {1, 0, 0}}}}
        }},
        {"morphogens", {
            {"A", {{"diffusion", 0.5}, {"decay", 0.02}}}
        }},
        {"organizers", json::array()},
        {"cellRules", {
            {"proliferation", {{"morphogen", "A"}, {"threshold", 0.3}, {"rate", 0.05}}},
            {"polarity", {{"axis", "AP"}, {"sensitivity", 0.8}}}
        }},
        {"mechanics", {
            {"restLength", 0.02}, {"stiffness", 50.0}, {"damping", 0.9}
        }},
        {"render", {
            {"skinThickness", 0.02}, {"subdivisions", 12},
            {"colors", {{"stem", {0.8, 0.8, 0.8}}}}
        }}
    };
    
    GenomeEvo genome = GenomeEvo::fromJson(j);
    
    EXPECT_EQ(genome.meta.id, "minimal");
    EXPECT_EQ(genome.morphogens.size(), 1);
    EXPECT_EQ(genome.organizers.size(), 0);
}

// Test: Optional fields have defaults
TEST(GenomeEvoSerialization, OptionalFieldsDefaults) {
    json j = {
        {"meta", {{"id", "test"}, {"generation", 0}}},
        {"axes", {
            {"AP", {{"direction", {0, 1, 0}}}},
            {"DV", {{"direction", {0, 0, 1}}}},
            {"LR", {{"direction", {1, 0, 0}}}}
        }},
        {"morphogens", {
            {"A", {{"diffusion", 0.5}, {"decay", 0.02}}}
        }},
        {"organizers", json::array()},
        {"cellRules", {
            {"proliferation", {{"morphogen", "A"}, {"threshold", 0.3}, {"rate", 0.05}}},
            {"polarity", {{"axis", "AP"}, {"sensitivity", 0.8}}}
        }},
        {"mechanics", {
            {"restLength", 0.02}, {"stiffness", 50.0}, {"damping", 0.9}
        }},
        {"render", {
            {"skinThickness", 0.02}, {"subdivisions", 12},
            {"colors", {{"stem", {0.8, 0.8, 0.8}}}}
        }}
    };
    
    GenomeEvo genome = GenomeEvo::fromJson(j);
    
    // Meta optional fields
    EXPECT_TRUE(genome.meta.parents.empty());
    EXPECT_TRUE(genome.meta.description.empty());
    
    // Development optional
    EXPECT_FALSE(genome.development.has_value());
    
    // Mechanics optional fields
    EXPECT_FLOAT_EQ(genome.mechanics.maxVelocity, 1.0f);  // Default
}

// Test: Differentiation rules serialization (simple)
TEST(GenomeEvoSerialization, SimpleDifferentiationRule) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    auto& diffRule = j["cellRules"]["differentiation"][0];
    EXPECT_EQ(diffRule["target"], "fin_cell");
    EXPECT_EQ(diffRule["morphogen"], "B");
    EXPECT_FLOAT_EQ(diffRule["min"], 0.5f);
    EXPECT_FLOAT_EQ(diffRule["max"], 1.0f);
}

// Test: Differentiation rules serialization (complex)
TEST(GenomeEvoSerialization, ComplexDifferentiationRule) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    auto& diffRule = j["cellRules"]["differentiation"][1];
    EXPECT_EQ(diffRule["target"], "head_cell");
    EXPECT_TRUE(diffRule.contains("conditions"));
    EXPECT_EQ(diffRule["conditions"].size(), 2);
    EXPECT_EQ(diffRule["conditions"][0]["morphogen"], "A");
}

// Test: Restored genome is valid
TEST(GenomeEvoSerialization, RestoredGenomeIsValid) {
    GenomeEvo original = createTestGenome();
    json j = original.toJson();
    GenomeEvo restored = GenomeEvo::fromJson(j);
    
    std::string errorMsg;
    EXPECT_TRUE(restored.validate(errorMsg)) << "Error: " << errorMsg;
}

// Test: JSON can be dumped as string
TEST(GenomeEvoSerialization, JsonDumpAsString) {
    GenomeEvo genome = createTestGenome();
    json j = genome.toJson();
    
    std::string jsonStr = j.dump(2);  // Pretty print with 2 spaces
    EXPECT_GT(jsonStr.length(), 100);
    EXPECT_NE(jsonStr.find("test_serialization"), std::string::npos);
}
