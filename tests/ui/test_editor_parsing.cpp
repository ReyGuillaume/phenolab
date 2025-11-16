/**
 * @file test_editor_parsing.cpp
 * @brief DEPRECATED - Tests pour l'intégration parsing/validation JSON (ancien système)
 * Phase 1.1 - Migration Evo-Devo
 * 
 * Ces tests vérifient que le pipeline parse → validate → develop fonctionne correctement.
 */

#if 0  // Désactivé - ancien système

#include <gtest/gtest.h>
#include "ui/EditorPanel.h"
// #include "core/GenomeParser.h"  // Ancien système supprimé
// #include "core/GenomeValidator.h"  // Ancien système supprimé
// #include "developer/SimpleDeveloper.h"  // Ancien système supprimé

using namespace PhenoLab;

class EditorParsingTest : public ::testing::Test {
protected:
    // Valid minimal genome JSON (structure from Phase 3 tests)
    std::string getValidMinimalGenome() {
        return R"({
            "meta": {
                "id": "test-minimal",
                "generation": 0,
                "lineage": []
            },
            "evolution": {
                "heritability": {
                    "parameterWeight": 0.9,
                    "structuralMutationProb": 0.1,
                    "crossoverProb": 0.5
                },
                "mutationOperators": {
                    "numericPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
                    "vectorPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
                    "swapProb": 0.05
                },
                "recombination": { "method": "uniform", "mixingRate": 0.5 }
            },
            "globalGradients": {
                "AP": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
                "DV": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
                "LR": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 }
            },
            "organizers": [],
            "spines": [
                {
                    "id": "spine-main",
                    "nodes": [
                        { "pos": [0, 0, 0], "radius": 0.2 }
                    ],
                    "growthRules": {
                        "elongationRate": 1.0,
                        "radiusShrinkRate": 1.0
                    },
                    "physicalConstraints": {
                        "rigidity": 0.5,
                        "elasticity": 0.5,
                        "maxBendAngle": 45
                    },
                    "appearance": {
                        "color": [1.0, 1.0, 1.0],
                        "roughness": 0.5,
                        "metallic": 0.0
                    },
                    "evoMeta": {
                        "mutationRate": 0.02,
                        "mutationMagnitude": 0.05
                    }
                }
            ],
            "attachments": [],
            "correlatedBlocks": [],
            "multiScale": {
                "levelCount": 1,
                "fractalDimension": 2.0,
                "scaleFactors": [1.0]
            }
        })";
    }
};

// Test 1: Parse JSON to Genome
TEST_F(EditorParsingTest, ParseJSONToGenome) {
    std::string validJSON = getValidMinimalGenome();
    
    ParseResult result = GenomeParser::parseFromJSON(validJSON);
    
    ASSERT_TRUE(result.isValid());
    EXPECT_TRUE(result.genome.has_value());
    EXPECT_FALSE(result.hasErrors());
    
    Genome genome = result.genome.value();
    EXPECT_EQ(genome.meta.id, "test-minimal");
}

// Test 2: Validate parsed genome
TEST_F(EditorParsingTest, ValidateParsedGenome) {
    std::string validJSON = getValidMinimalGenome();
    
    ParseResult parseResult = GenomeParser::parseFromJSON(validJSON);
    ASSERT_TRUE(parseResult.isValid());
    
    Genome genome = parseResult.genome.value();
    ValidationReport validation = GenomeValidator::validateGenome(genome);
    
    EXPECT_TRUE(validation.isValid());
    EXPECT_FALSE(validation.hasErrors());
}

// Test 3: Full pipeline parse → validate → develop
TEST_F(EditorParsingTest, FullPipeline) {
    std::string validJSON = getValidMinimalGenome();
    
    // Phase 1: Parse
    ParseResult parseResult = GenomeParser::parseFromJSON(validJSON);
    ASSERT_TRUE(parseResult.isValid());
    
    // Phase 2: Validate
    Genome genome = parseResult.genome.value();
    ValidationReport validation = GenomeValidator::validateGenome(genome);
    EXPECT_TRUE(validation.isValid());
    
    // Phase 3: Develop
    SimpleDeveloper developer;
    Phenotype phenotype = developer.develop(genome);
    
    // SimpleDeveloper may return empty phenotype for minimal genome - that's OK
    // The important part is that the pipeline completes without errors
}

// Test 4: JSON syntax error handling
TEST_F(EditorParsingTest, JSONSyntaxError) {
    std::string invalidJSON = "{invalid json";
    
    // Parser may catch JSON exceptions internally
    // Either it throws or returns invalid ParseResult
    try {
        ParseResult result = GenomeParser::parseFromJSON(invalidJSON);
        // If no exception, result should be invalid
        EXPECT_FALSE(result.isValid());
    } catch (const nlohmann::json::exception&) {
        // Exception is also acceptable
        SUCCEED();
    }
}

// Test 5: Parse error detection
TEST_F(EditorParsingTest, ParseErrorDetection) {
    std::string incompleteJSON = R"({
        "meta": {
            "generation": 0,
            "lineage": []
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(incompleteJSON);
    EXPECT_FALSE(result.isValid());
    EXPECT_GT(result.errors.size(), 0);
}

#endif  // Fin désactivation - ancien système

