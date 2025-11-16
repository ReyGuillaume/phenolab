#include <gtest/gtest.h>
#include "core/evo/GenomeEvo.h"

using namespace phenolab;

// Helper to create a minimal valid genome
GenomeEvo createMinimalValidGenome() {
    GenomeEvo genome;
    
    genome.meta.id = "minimal";
    genome.meta.generation = 0;
    
    genome.axes.AP.direction = Vec3(0.0f, 1.0f, 0.0f);
    genome.axes.DV.direction = Vec3(0.0f, 0.0f, 1.0f);
    genome.axes.LR.direction = Vec3(1.0f, 0.0f, 0.0f);
    
    MorphogenDef morph;
    morph.diffusion = 0.5f;
    morph.decay = 0.02f;
    genome.morphogens["A"] = morph;
    
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0.0f, 0.0f, 0.0f);
    org.rate = 1.0f;
    org.radius = 0.2f;
    genome.organizers.push_back(org);
    
    genome.cellRules.proliferation.morphogen = "A";
    genome.cellRules.proliferation.threshold = 0.3f;
    genome.cellRules.proliferation.rate = 0.05f;
    
    genome.cellRules.polarity.axis = "AP";
    genome.cellRules.polarity.sensitivity = 0.8f;
    
    genome.mechanics.restLength = 0.02f;
    genome.mechanics.stiffness = 50.0f;
    genome.mechanics.damping = 0.9f;
    
    genome.render.skinThickness = 0.02f;
    genome.render.subdivisions = 12;
    genome.render.colors["stem"] = Color(0.8f, 0.8f, 0.8f);
    
    return genome;
}

// Test: Valid minimal genome passes validation
TEST(GenomeEvoValidation, MinimalValidGenome) {
    GenomeEvo genome = createMinimalValidGenome();
    std::string errorMsg;
    EXPECT_TRUE(genome.validate(errorMsg)) << "Error: " << errorMsg;
}

// Test: Empty ID fails validation
TEST(GenomeEvoValidation, EmptyIdFails) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.meta.id = "";
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("id"), std::string::npos);
}

// Test: Negative generation fails
TEST(GenomeEvoValidation, NegativeGenerationFails) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.meta.generation = -1;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("generation"), std::string::npos);
}

// Test: No morphogens fails
TEST(GenomeEvoValidation, NoMorphogensFails) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.morphogens.clear();
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("morphogen"), std::string::npos);
}

// Test: Invalid morphogen reference in organizer
TEST(GenomeEvoValidation, InvalidMorphogenReferenceInOrganizer) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.organizers[0].morphogen = "NonExistent";
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("NonExistent"), std::string::npos);
}

// Test: Invalid morphogen reference in proliferation
TEST(GenomeEvoValidation, InvalidMorphogenReferenceInProliferation) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.cellRules.proliferation.morphogen = "NonExistent";
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("NonExistent"), std::string::npos);
}

// Test: Invalid morphogen reference in differentiation (simple)
TEST(GenomeEvoValidation, InvalidMorphogenReferenceInDifferentiation) {
    GenomeEvo genome = createMinimalValidGenome();
    
    DifferentiationRule rule;
    rule.target = "fin_cell";
    rule.morphogen = "NonExistent";
    rule.min = 0.5f;
    rule.max = 1.0f;
    genome.cellRules.differentiation.push_back(rule);
    
    genome.render.colors["fin_cell"] = Color(0.3f, 0.6f, 0.9f);
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("NonExistent"), std::string::npos);
}

// Test: Invalid morphogen reference in complex differentiation
TEST(GenomeEvoValidation, InvalidMorphogenReferenceInComplexDifferentiation) {
    GenomeEvo genome = createMinimalValidGenome();
    
    DifferentiationRule rule;
    rule.target = "head_cell";
    
    MorphogenCondition cond;
    cond.morphogen = "NonExistent";
    cond.min = 0.6f;
    cond.max = 1.0f;
    rule.conditions.push_back(cond);
    
    genome.cellRules.differentiation.push_back(rule);
    genome.render.colors["head_cell"] = Color(0.9f, 0.5f, 0.2f);
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("NonExistent"), std::string::npos);
}

// Test: Invalid axis reference
TEST(GenomeEvoValidation, InvalidAxisReference) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.cellRules.polarity.axis = "XY";  // Invalid
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("axis"), std::string::npos);
}

// Test: MorphogenDef diffusion out of bounds
TEST(GenomeEvoValidation, MorphogenDiffusionOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.morphogens["A"].diffusion = 1.5f;  // > 1.0
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("diffusion"), std::string::npos);
}

// Test: MorphogenDef decay out of bounds
TEST(GenomeEvoValidation, MorphogenDecayOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.morphogens["A"].decay = -0.1f;  // < 0.0
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("decay"), std::string::npos);
}

// Test: Negative production fails
TEST(GenomeEvoValidation, NegativeProductionFails) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.morphogens["A"].production = -0.1f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("production"), std::string::npos);
}

// Test: Organizer negative rate
TEST(GenomeEvoValidation, OrganizerNegativeRate) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.organizers[0].rate = -1.0f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("rate"), std::string::npos);
}

// Test: Organizer negative radius
TEST(GenomeEvoValidation, OrganizerNegativeRadius) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.organizers[0].radius = -0.1f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("radius"), std::string::npos);
}

// Test: Proliferation threshold out of bounds
TEST(GenomeEvoValidation, ProliferationThresholdOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.cellRules.proliferation.threshold = 1.5f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("threshold"), std::string::npos);
}

// Test: Proliferation rate out of bounds
TEST(GenomeEvoValidation, ProliferationRateOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.cellRules.proliferation.rate = -0.1f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("rate"), std::string::npos);
}

// Test: Differentiation min >= max
TEST(GenomeEvoValidation, DifferentiationMinGreaterThanMax) {
    GenomeEvo genome = createMinimalValidGenome();
    
    DifferentiationRule rule;
    rule.target = "fin_cell";
    rule.morphogen = "A";
    rule.min = 0.8f;
    rule.max = 0.5f;  // min > max
    genome.cellRules.differentiation.push_back(rule);
    
    genome.render.colors["fin_cell"] = Color(0.3f, 0.6f, 0.9f);
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("min"), std::string::npos);
}

// Test: Differentiation probability out of bounds
TEST(GenomeEvoValidation, DifferentiationProbabilityOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    
    DifferentiationRule rule;
    rule.target = "fin_cell";
    rule.morphogen = "A";
    rule.min = 0.5f;
    rule.max = 1.0f;
    rule.probability = 1.5f;  // > 1.0
    genome.cellRules.differentiation.push_back(rule);
    
    genome.render.colors["fin_cell"] = Color(0.3f, 0.6f, 0.9f);
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("probability"), std::string::npos);
}

// Test: Polarity sensitivity out of bounds
TEST(GenomeEvoValidation, PolaritySensitivityOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.cellRules.polarity.sensitivity = 1.2f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("sensitivity"), std::string::npos);
}

// Test: Mechanics restLength <= 0
TEST(GenomeEvoValidation, MechanicsRestLengthInvalid) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.mechanics.restLength = 0.0f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("restLength"), std::string::npos);
}

// Test: Mechanics stiffness <= 0
TEST(GenomeEvoValidation, MechanicsStiffnessInvalid) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.mechanics.stiffness = -10.0f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("stiffness"), std::string::npos);
}

// Test: Mechanics damping out of bounds
TEST(GenomeEvoValidation, MechanicsDampingOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.mechanics.damping = 1.5f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("damping"), std::string::npos);
}

// Test: Render skinThickness <= 0
TEST(GenomeEvoValidation, RenderSkinThicknessInvalid) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.render.skinThickness = 0.0f;
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("skinThickness"), std::string::npos);
}

// Test: Render subdivisions out of bounds
TEST(GenomeEvoValidation, RenderSubdivisionsOutOfBounds) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.render.subdivisions = 50;  // > 32
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("subdivisions"), std::string::npos);
}

// Test: Missing stem color
TEST(GenomeEvoValidation, MissingStemColor) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.render.colors.clear();
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("stem"), std::string::npos);
}

// Test: Differentiation target without color
TEST(GenomeEvoValidation, DifferentiationTargetWithoutColor) {
    GenomeEvo genome = createMinimalValidGenome();
    
    DifferentiationRule rule;
    rule.target = "fin_cell";
    rule.morphogen = "A";
    rule.min = 0.5f;
    rule.max = 1.0f;
    genome.cellRules.differentiation.push_back(rule);
    
    // Don't add color for fin_cell
    
    std::string errorMsg;
    EXPECT_FALSE(genome.validate(errorMsg));
    EXPECT_NE(errorMsg.find("fin_cell"), std::string::npos);
    EXPECT_NE(errorMsg.find("color"), std::string::npos);
}

// Test: Warnings for no organizers
TEST(GenomeEvoValidation, WarningNoOrganizers) {
    GenomeEvo genome = createMinimalValidGenome();
    genome.organizers.clear();
    
    auto warnings = genome.getWarnings();
    EXPECT_GT(warnings.size(), 0);
    bool foundWarning = false;
    for (const auto& w : warnings) {
        if (w.find("organizer") != std::string::npos) {
            foundWarning = true;
            break;
        }
    }
    EXPECT_TRUE(foundWarning);
}

// Test: Warnings for no differentiation rules
TEST(GenomeEvoValidation, WarningNoDifferentiation) {
    GenomeEvo genome = createMinimalValidGenome();
    // No differentiation rules by default
    
    auto warnings = genome.getWarnings();
    EXPECT_GT(warnings.size(), 0);
    bool foundWarning = false;
    for (const auto& w : warnings) {
        if (w.find("differentiation") != std::string::npos) {
            foundWarning = true;
            break;
        }
    }
    EXPECT_TRUE(foundWarning);
}
