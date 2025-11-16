#include <gtest/gtest.h>
#include "core/evo/GenomeEvo.h"

using namespace phenolab;

// Test MetaData structure
TEST(GenomeEvoStructures, MetaData) {
    MetaData meta;
    meta.id = "test_genome";
    meta.generation = 5;
    meta.parents = {"parent1", "parent2"};
    meta.description = "Test genome";
    meta.author = "Test Author";
    meta.date = "2025-11-16";

    EXPECT_EQ(meta.id, "test_genome");
    EXPECT_EQ(meta.generation, 5);
    EXPECT_EQ(meta.parents.size(), 2);
    EXPECT_EQ(meta.description, "Test genome");
}

// Test Vec3 structure
TEST(GenomeEvoStructures, Vec3) {
    Vec3 v(1.0f, 2.0f, 3.0f);
    EXPECT_FLOAT_EQ(v.x, 1.0f);
    EXPECT_FLOAT_EQ(v.y, 2.0f);
    EXPECT_FLOAT_EQ(v.z, 3.0f);

    float len = v.length();
    EXPECT_NEAR(len, 3.741657f, 0.0001f);

    Vec3 norm = v.normalized();
    EXPECT_NEAR(norm.length(), 1.0f, 0.0001f);
}

// Test Axis structure
TEST(GenomeEvoStructures, Axis) {
    Axis axis;
    axis.source = Vec3(1.0f, 2.0f, 3.0f);
    axis.direction = Vec3(0.0f, 1.0f, 0.0f);

    EXPECT_FLOAT_EQ(axis.source.x, 1.0f);
    EXPECT_FLOAT_EQ(axis.direction.y, 1.0f);
}

// Test Axes structure
TEST(GenomeEvoStructures, Axes) {
    Axes axes;
    axes.AP.direction = Vec3(0.0f, 1.0f, 0.0f);
    axes.DV.direction = Vec3(0.0f, 0.0f, 1.0f);
    axes.LR.direction = Vec3(1.0f, 0.0f, 0.0f);

    EXPECT_FLOAT_EQ(axes.AP.direction.y, 1.0f);
    EXPECT_FLOAT_EQ(axes.DV.direction.z, 1.0f);
    EXPECT_FLOAT_EQ(axes.LR.direction.x, 1.0f);
}

// Test MorphogenDef structure
TEST(GenomeEvoStructures, Morphogen) {
    MorphogenDef morph;
    morph.diffusion = 0.8f;
    morph.decay = 0.02f;
    morph.production = 0.0f;

    EXPECT_FLOAT_EQ(morph.diffusion, 0.8f);
    EXPECT_FLOAT_EQ(morph.decay, 0.02f);
    EXPECT_FLOAT_EQ(morph.production, 0.0f);
}

// Test Organizer structure
TEST(GenomeEvoStructures, Organizer) {
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0.0f, 0.5f, 0.0f);
    org.rate = 1.0f;
    org.radius = 0.3f;

    EXPECT_EQ(org.type, Organizer::Type::SOURCE);
    EXPECT_EQ(org.morphogen, "A");
    EXPECT_FLOAT_EQ(org.pos.y, 0.5f);
    EXPECT_FLOAT_EQ(org.rate, 1.0f);
    EXPECT_FLOAT_EQ(org.radius, 0.3f);
}

// Test ProliferationRule structure
TEST(GenomeEvoStructures, ProliferationRule) {
    ProliferationRule rule;
    rule.morphogen = "A";
    rule.threshold = 0.3f;
    rule.rate = 0.05f;
    rule.maxDivisions = 8;

    EXPECT_EQ(rule.morphogen, "A");
    EXPECT_FLOAT_EQ(rule.threshold, 0.3f);
    EXPECT_FLOAT_EQ(rule.rate, 0.05f);
    EXPECT_EQ(rule.maxDivisions, 8);
}

// Test DifferentiationRule structure (simple)
TEST(GenomeEvoStructures, DifferentiationRuleSimple) {
    DifferentiationRule rule;
    rule.target = "fin_cell";
    rule.morphogen = "B";
    rule.min = 0.5f;
    rule.max = 1.0f;
    rule.probability = 0.8f;

    EXPECT_EQ(rule.target, "fin_cell");
    EXPECT_EQ(rule.morphogen, "B");
    EXPECT_FLOAT_EQ(rule.min, 0.5f);
    EXPECT_FLOAT_EQ(rule.max, 1.0f);
    EXPECT_FLOAT_EQ(rule.probability, 0.8f);
    EXPECT_TRUE(rule.isSimpleRule());
    EXPECT_FALSE(rule.isComplexRule());
}

// Test DifferentiationRule structure (complex)
TEST(GenomeEvoStructures, DifferentiationRuleComplex) {
    DifferentiationRule rule;
    rule.target = "head_cell";
    
    MorphogenCondition cond1;
    cond1.morphogen = "A";
    cond1.min = 0.6f;
    cond1.max = 1.0f;
    rule.conditions.push_back(cond1);
    
    MorphogenCondition cond2;
    cond2.morphogen = "B";
    cond2.min = 0.0f;
    cond2.max = 0.2f;
    rule.conditions.push_back(cond2);
    
    rule.probability = 0.9f;

    EXPECT_EQ(rule.target, "head_cell");
    EXPECT_EQ(rule.conditions.size(), 2);
    EXPECT_FALSE(rule.isSimpleRule());
    EXPECT_TRUE(rule.isComplexRule());
    EXPECT_FLOAT_EQ(rule.probability, 0.9f);
}

// Test PolarityRule structure
TEST(GenomeEvoStructures, PolarityRule) {
    PolarityRule rule;
    rule.axis = "AP";
    rule.sensitivity = 0.8f;
    rule.morphogenGradient = "A";

    EXPECT_EQ(rule.axis, "AP");
    EXPECT_FLOAT_EQ(rule.sensitivity, 0.8f);
    EXPECT_EQ(rule.morphogenGradient, "A");
}

// Test CellRules structure
TEST(GenomeEvoStructures, CellRules) {
    CellRules rules;
    rules.proliferation.morphogen = "A";
    rules.proliferation.threshold = 0.3f;
    
    DifferentiationRule diff;
    diff.target = "fin_cell";
    diff.morphogen = "B";
    diff.min = 0.5f;
    diff.max = 1.0f;
    rules.differentiation.push_back(diff);
    
    rules.polarity.axis = "AP";
    rules.polarity.sensitivity = 0.8f;

    EXPECT_EQ(rules.proliferation.morphogen, "A");
    EXPECT_EQ(rules.differentiation.size(), 1);
    EXPECT_EQ(rules.polarity.axis, "AP");
}

// Test Mechanics structure
TEST(GenomeEvoStructures, Mechanics) {
    Mechanics mech;
    mech.restLength = 0.02f;
    mech.stiffness = 50.0f;
    mech.damping = 0.9f;
    mech.repulsionRadius = 0.015f;
    mech.repulsionStrength = 100.0f;
    mech.gravity = Vec3(0.0f, -0.01f, 0.0f);
    mech.maxVelocity = 0.1f;
    mech.timeStep = 0.1f;

    EXPECT_FLOAT_EQ(mech.restLength, 0.02f);
    EXPECT_FLOAT_EQ(mech.stiffness, 50.0f);
    EXPECT_FLOAT_EQ(mech.damping, 0.9f);
    EXPECT_FLOAT_EQ(mech.gravity.y, -0.01f);
}

// Test Color structure
TEST(GenomeEvoStructures, Color) {
    Color color(0.3f, 0.6f, 0.9f);
    EXPECT_FLOAT_EQ(color.r, 0.3f);
    EXPECT_FLOAT_EQ(color.g, 0.6f);
    EXPECT_FLOAT_EQ(color.b, 0.9f);
}

// Test MaterialProps structure
TEST(GenomeEvoStructures, MaterialProps) {
    MaterialProps mat;
    mat.roughness = 0.5f;
    mat.metallic = 0.2f;

    EXPECT_FLOAT_EQ(mat.roughness, 0.5f);
    EXPECT_FLOAT_EQ(mat.metallic, 0.2f);
}

// Test RenderParams structure
TEST(GenomeEvoStructures, RenderParams) {
    RenderParams render;
    render.skinThickness = 0.02f;
    render.subdivisions = 12;
    render.algorithm = "metaballs";
    
    render.colors["stem"] = Color(0.8f, 0.8f, 0.8f);
    render.colors["fin_cell"] = Color(0.3f, 0.6f, 0.9f);
    
    MaterialProps mat;
    mat.roughness = 0.8f;
    mat.metallic = 0.0f;
    render.materials["stem"] = mat;

    EXPECT_FLOAT_EQ(render.skinThickness, 0.02f);
    EXPECT_EQ(render.subdivisions, 12);
    EXPECT_EQ(render.algorithm, "metaballs");
    EXPECT_EQ(render.colors.size(), 2);
    EXPECT_EQ(render.materials.size(), 1);
}

// Test Development structure
TEST(GenomeEvoStructures, Development) {
    Development dev;
    dev.maxSteps = 100;
    dev.stopConditions.minCells = 10;
    dev.stopConditions.maxCells = 1000;
    dev.stopConditions.stabilization = true;
    dev.stopConditions.stabilizationThreshold = 0.01f;
    dev.initialCells = 1;
    dev.initialPosition = Vec3(0.0f, 0.0f, 0.0f);
    dev.initialType = "stem";

    EXPECT_EQ(dev.maxSteps, 100);
    EXPECT_EQ(dev.stopConditions.minCells, 10);
    EXPECT_EQ(dev.stopConditions.maxCells, 1000);
    EXPECT_TRUE(dev.stopConditions.stabilization);
    EXPECT_EQ(dev.initialType, "stem");
}

// Test GenomeEvo structure
TEST(GenomeEvoStructures, GenomeEvo) {
    GenomeEvo genome;
    
    genome.meta.id = "test";
    genome.meta.generation = 0;
    
    genome.morphogens["A"] = MorphogenDef();
    genome.morphogens["A"].diffusion = 0.8f;
    
    Organizer org;
    org.type = Organizer::Type::SOURCE;
    org.morphogen = "A";
    org.pos = Vec3(0.0f, 0.5f, 0.0f);
    genome.organizers.push_back(org);
    
    genome.cellRules.proliferation.morphogen = "A";
    genome.cellRules.polarity.axis = "AP";
    
    genome.render.colors["stem"] = Color(0.8f, 0.8f, 0.8f);

    EXPECT_EQ(genome.meta.id, "test");
    EXPECT_EQ(genome.morphogens.size(), 1);
    EXPECT_EQ(genome.organizers.size(), 1);
    EXPECT_EQ(genome.render.colors.size(), 1);
}
