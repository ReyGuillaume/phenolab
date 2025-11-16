/**
 * @file test_genome_parser.cpp
 * @brief DEPRECATED - Tests pour GenomeParser (ancien système)
 * Phase 1.1 - Migration vers système Evo-Devo
 */

#if 0  // Désactivé - ancien système

#include <gtest/gtest.h>
// #include "../../src/core/GenomeParser.h"  // Fichier supprimé
// #include "../../src/core/Genome.h"  // Fichier supprimé

using namespace PhenoLab;

// ========================================
// Tests parsing valide
// ========================================

TEST(GenomeParserTest, ParseValidCompleteGenome) {
    std::string validJSON = R"({
        "meta": {
            "id": "test-001",
            "generation": 5,
            "lineage": ["parent-A", "parent-B"]
        },
        "evolution": {
            "heritability": {
                "parameterWeight": 0.95,
                "structuralMutationProb": 0.08,
                "crossoverProb": 0.7
            },
            "mutationOperators": {
                "numericPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
                "vectorPerturb": { "type": "gaussian", "sigmaFactor": 0.8 },
                "swapProb": 0.02
            },
            "recombination": { "method": "twoPoint", "mixingRate": 0.5 }
        },
        "globalGradients": {
            "AP": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
            "DV": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
            "LR": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 }
        },
        "organizers": [
            {
                "id": "org-head",
                "position": [0, 0, 0],
                "radius": 0.2,
                "intensity": 1.0,
                "falloff": 0.5,
                "persistence": 0.9
            }
        ],
        "spines": [
            {
                "id": "spine-main",
                "nodes": [
                    { "pos": [0, 0, 0], "radius": 0.2 },
                    { "pos": [1, 0, 0], "radius": 0.18 },
                    { "pos": [2, 0, 0], "radius": 0.15 }
                ],
                "growthRules": {
                    "elongationRate": 1.0,
                    "radiusShrinkRate": 0.9
                },
                "physicalConstraints": {
                    "rigidity": 0.5,
                    "elasticity": 0.6,
                    "maxBendAngle": 45
                },
                "appearance": {
                    "color": [0.8, 0.6, 0.4],
                    "roughness": 0.2,
                    "metallic": 0.0
                },
                "evoMeta": {
                    "mutationRate": 0.02,
                    "mutationMagnitude": 0.05
                }
            }
        ],
        "attachments": [
            {
                "id": "fin-left",
                "type": "planar",
                "parentNode": 1,
                "orientation": [0, 1, 0],
                "size": [0.3, 0.2],
                "physicalConstraints": {
                    "rigidity": 0.6,
                    "elasticity": 0.5
                },
                "appearance": {
                    "color": [0.6, 0.4, 0.3],
                    "roughness": 0.25
                },
                "evoMeta": {
                    "mutationRate": 0.03
                }
            }
        ],
        "correlatedBlocks": [
            {
                "id": 0,
                "members": ["spine-main", "fin-left"],
                "mutationCoupling": 0.5
            }
        ],
        "multiScale": {
            "macro": ["spine-main"],
            "meso": ["fin-left"],
            "micro": []
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(validJSON);
    
    EXPECT_TRUE(result.isValid());
    EXPECT_FALSE(result.hasErrors());
    ASSERT_TRUE(result.genome.has_value());
    
    const Genome& g = result.genome.value();
    
    // Vérifier meta
    EXPECT_EQ(g.meta.id, "test-001");
    EXPECT_EQ(g.meta.generation, 5);
    ASSERT_EQ(g.meta.lineage.size(), 2);
    
    // Vérifier evolution
    EXPECT_DOUBLE_EQ(g.evolution.heritability.parameterWeight, 0.95);
    EXPECT_DOUBLE_EQ(g.evolution.mutationOperators.swapProb, 0.02);
    
    // Vérifier gradients
    EXPECT_DOUBLE_EQ(g.globalGradients.AP.value, 0.5);
    
    // Vérifier organizers
    ASSERT_EQ(g.organizers.size(), 1);
    EXPECT_EQ(g.organizers[0].id, "org-head");
    EXPECT_DOUBLE_EQ(g.organizers[0].radius, 0.2);
    
    // Vérifier spines
    ASSERT_EQ(g.spines.size(), 1);
    EXPECT_EQ(g.spines[0].id, "spine-main");
    ASSERT_EQ(g.spines[0].nodes.size(), 3);
    EXPECT_DOUBLE_EQ(g.spines[0].nodes[1].radius, 0.18);
    
    // Vérifier attachments
    ASSERT_EQ(g.attachments.size(), 1);
    EXPECT_EQ(g.attachments[0].id, "fin-left");
    EXPECT_EQ(g.attachments[0].type, "planar");
    EXPECT_EQ(g.attachments[0].parentNode, 1);
    
    // Vérifier correlatedBlocks
    ASSERT_EQ(g.correlatedBlocks.size(), 1);
    EXPECT_EQ(g.correlatedBlocks[0].id, 0);
    ASSERT_EQ(g.correlatedBlocks[0].members.size(), 2);
    
    // Vérifier multiScale
    ASSERT_EQ(g.multiScale.macro.size(), 1);
    ASSERT_EQ(g.multiScale.meso.size(), 1);
    EXPECT_TRUE(g.multiScale.micro.empty());
}

TEST(GenomeParserTest, ParseMinimalGenome) {
    std::string minimalJSON = R"({
        "meta": {
            "id": "minimal-001"
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(minimalJSON);
    
    // Devrait être valide avec warnings pour champs manquants
    EXPECT_TRUE(result.isValid());
    EXPECT_FALSE(result.hasErrors());
    EXPECT_TRUE(result.hasWarnings());
    ASSERT_TRUE(result.genome.has_value());
    
    const Genome& g = result.genome.value();
    EXPECT_EQ(g.meta.id, "minimal-001");
    EXPECT_EQ(g.meta.generation, 0);  // Valeur par défaut
    EXPECT_TRUE(g.organizers.empty());
    EXPECT_TRUE(g.spines.empty());
}

// ========================================
// Tests parsing invalide - syntaxe JSON
// ========================================

TEST(GenomeParserTest, ParseInvalidJSONSyntax) {
    std::string invalidJSON = R"({
        "meta": {
            "id": "test-001",
            "generation": 5
        }  // Missing closing brace
    )";
    
    ParseResult result = GenomeParser::parseFromJSON(invalidJSON);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
    EXPECT_FALSE(result.genome.has_value());
    
    ASSERT_GT(result.errors.size(), 0);
    EXPECT_EQ(result.errors[0].level, ErrorLevel::ERROR);
    EXPECT_EQ(result.errors[0].field, "root");
}

TEST(GenomeParserTest, ParseEmptyString) {
    std::string emptyJSON = "";
    
    ParseResult result = GenomeParser::parseFromJSON(emptyJSON);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

// ========================================
// Tests validation - champs obligatoires
// ========================================

TEST(GenomeParserTest, MissingMetaId) {
    std::string jsonNoId = R"({
        "meta": {
            "generation": 5
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(jsonNoId);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
    
    // Chercher erreur sur meta.id
    bool foundError = false;
    for (const auto& err : result.errors) {
        if (err.level == ErrorLevel::ERROR && err.field == "meta.id") {
            foundError = true;
            break;
        }
    }
    EXPECT_TRUE(foundError);
}

TEST(GenomeParserTest, SpineMissingId) {
    std::string json = R"({
        "meta": { "id": "test" },
        "spines": [
            {
                "nodes": [
                    { "pos": [0,0,0], "radius": 0.2 }
                ]
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
    
    // Chercher erreur sur spines[0].id
    bool foundError = false;
    for (const auto& err : result.errors) {
        if (err.level == ErrorLevel::ERROR && err.field.find("spines[0].id") != std::string::npos) {
            foundError = true;
            break;
        }
    }
    EXPECT_TRUE(foundError);
}

TEST(GenomeParserTest, SpineEmptyNodes) {
    std::string json = R"({
        "meta": { "id": "test" },
        "spines": [
            {
                "id": "spine-main",
                "nodes": []
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

// ========================================
// Tests validation - valeurs limites
// ========================================

TEST(GenomeParserTest, ProbabilityOutOfRange) {
    std::string json = R"({
        "meta": { "id": "test" },
        "evolution": {
            "heritability": {
                "crossoverProb": 1.5
            }
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
    
    // Vérifier erreur sur crossoverProb
    bool foundError = false;
    for (const auto& err : result.errors) {
        if (err.level == ErrorLevel::ERROR && 
            err.field.find("crossoverProb") != std::string::npos &&
            (err.message.find("[0, 1]") != std::string::npos || err.message.find("1.5") != std::string::npos)) {
            foundError = true;
            break;
        }
    }
    EXPECT_TRUE(foundError);
}

TEST(GenomeParserTest, NegativeProbability) {
    std::string json = R"({
        "meta": { "id": "test" },
        "evolution": {
            "mutationOperators": {
                "swapProb": -0.1
            }
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

TEST(GenomeParserTest, NegativeRadius) {
    std::string json = R"({
        "meta": { "id": "test" },
        "organizers": [
            {
                "id": "org-1",
                "position": [0, 0, 0],
                "radius": -0.5
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
    
    // Vérifier erreur sur radius
    bool foundError = false;
    for (const auto& err : result.errors) {
        if (err.level == ErrorLevel::ERROR && 
            err.field.find("organizers[0].radius") != std::string::npos) {
            foundError = true;
            break;
        }
    }
    EXPECT_TRUE(foundError);
}

TEST(GenomeParserTest, RigidityOutOfRange) {
    std::string json = R"({
        "meta": { "id": "test" },
        "spines": [
            {
                "id": "spine-1",
                "nodes": [{"pos": [0,0,0], "radius": 0.1}],
                "physicalConstraints": {
                    "rigidity": 2.0
                }
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

TEST(GenomeParserTest, MaxBendAngleOutOfRange) {
    std::string json = R"({
        "meta": { "id": "test" },
        "spines": [
            {
                "id": "spine-1",
                "nodes": [{"pos": [0,0,0], "radius": 0.1}],
                "physicalConstraints": {
                    "maxBendAngle": 200
                }
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

TEST(GenomeParserTest, NegativeParentNode) {
    std::string json = R"({
        "meta": { "id": "test" },
        "attachments": [
            {
                "id": "att-1",
                "type": "planar",
                "parentNode": -1
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

// ========================================
// Tests validation - types incorrects
// ========================================

TEST(GenomeParserTest, InvalidVec3Format) {
    std::string json = R"({
        "meta": { "id": "test" },
        "organizers": [
            {
                "id": "org-1",
                "position": [0, 0]
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

TEST(GenomeParserTest, Vec3NotArray) {
    std::string json = R"({
        "meta": { "id": "test" },
        "organizers": [
            {
                "id": "org-1",
                "position": "invalid"
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

TEST(GenomeParserTest, GenerationNotInteger) {
    std::string json = R"({
        "meta": {
            "id": "test",
            "generation": "five"
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_FALSE(result.isValid());
    EXPECT_TRUE(result.hasErrors());
}

// ========================================
// Tests valeurs par défaut
// ========================================

TEST(GenomeParserTest, DefaultEvolutionValues) {
    std::string json = R"({
        "meta": { "id": "test" }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_TRUE(result.isValid());
    ASSERT_TRUE(result.genome.has_value());
    
    const Genome& g = result.genome.value();
    
    // Vérifier valeurs par défaut Evolution
    EXPECT_DOUBLE_EQ(g.evolution.heritability.parameterWeight, 1.0);
    EXPECT_DOUBLE_EQ(g.evolution.heritability.structuralMutationProb, 0.0);
    EXPECT_EQ(g.evolution.recombination.method, "twoPoint");
}

TEST(GenomeParserTest, DefaultGlobalGradients) {
    std::string json = R"({
        "meta": { "id": "test" }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_TRUE(result.isValid());
    ASSERT_TRUE(result.genome.has_value());
    
    const Genome& g = result.genome.value();
    
    // Vérifier valeurs par défaut GlobalGradients
    EXPECT_DOUBLE_EQ(g.globalGradients.AP.value, 0.5);
    EXPECT_DOUBLE_EQ(g.globalGradients.DV.value, 0.5);
    EXPECT_DOUBLE_EQ(g.globalGradients.LR.value, 0.5);
}

TEST(GenomeParserTest, PartialOrganizerWithDefaults) {
    std::string json = R"({
        "meta": { "id": "test" },
        "organizers": [
            {
                "id": "org-1",
                "position": [0, 0, 0]
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_TRUE(result.isValid());
    ASSERT_TRUE(result.genome.has_value());
    
    const Genome& g = result.genome.value();
    ASSERT_EQ(g.organizers.size(), 1);
    
    // Vérifier valeurs par défaut
    EXPECT_DOUBLE_EQ(g.organizers[0].radius, 0.1);
    EXPECT_DOUBLE_EQ(g.organizers[0].intensity, 1.0);
    EXPECT_DOUBLE_EQ(g.organizers[0].falloff, 1.0);
}

// ========================================
// Tests tableaux multiples
// ========================================

TEST(GenomeParserTest, MultipleOrganizers) {
    std::string json = R"({
        "meta": { "id": "test" },
        "organizers": [
            { "id": "org-1", "position": [0,0,0], "radius": 0.1 },
            { "id": "org-2", "position": [1,0,0], "radius": 0.2 },
            { "id": "org-3", "position": [2,0,0], "radius": 0.15 }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_TRUE(result.isValid());
    ASSERT_TRUE(result.genome.has_value());
    
    const Genome& g = result.genome.value();
    ASSERT_EQ(g.organizers.size(), 3);
    EXPECT_EQ(g.organizers[1].id, "org-2");
    EXPECT_DOUBLE_EQ(g.organizers[1].radius, 0.2);
}

TEST(GenomeParserTest, MultipleSpinesWithMultipleNodes) {
    std::string json = R"({
        "meta": { "id": "test" },
        "spines": [
            {
                "id": "spine-1",
                "nodes": [
                    {"pos": [0,0,0], "radius": 0.2},
                    {"pos": [1,0,0], "radius": 0.18}
                ]
            },
            {
                "id": "spine-2",
                "nodes": [
                    {"pos": [0,1,0], "radius": 0.15},
                    {"pos": [0,2,0], "radius": 0.12},
                    {"pos": [0,3,0], "radius": 0.1}
                ]
            }
        ]
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_TRUE(result.isValid());
    ASSERT_TRUE(result.genome.has_value());
    
    const Genome& g = result.genome.value();
    ASSERT_EQ(g.spines.size(), 2);
    EXPECT_EQ(g.spines[0].id, "spine-1");
    ASSERT_EQ(g.spines[0].nodes.size(), 2);
    EXPECT_EQ(g.spines[1].id, "spine-2");
    ASSERT_EQ(g.spines[1].nodes.size(), 3);
}

// ========================================
// Tests messages d'erreur
// ========================================

TEST(GenomeParserTest, ErrorMessagesHaveSuggestions) {
    std::string json = R"({
        "meta": { "id": "test" },
        "evolution": {
            "heritability": {
                "crossoverProb": 1.8
            }
        }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_TRUE(result.hasErrors());
    
    // Vérifier qu'au moins une erreur a une suggestion
    bool hasSuggestion = false;
    for (const auto& err : result.errors) {
        if (err.level == ErrorLevel::ERROR && !err.suggestion.empty()) {
            hasSuggestion = true;
            break;
        }
    }
    EXPECT_TRUE(hasSuggestion);
}

TEST(GenomeParserTest, WarningMessagesForMissingOptionalFields) {
    std::string json = R"({
        "meta": { "id": "test" }
    })";
    
    ParseResult result = GenomeParser::parseFromJSON(json);
    
    EXPECT_TRUE(result.hasWarnings());
    EXPECT_FALSE(result.hasErrors());
    
    // Doit avoir des warnings pour evolution, globalGradients manquants
    int warningCount = 0;
    for (const auto& err : result.errors) {
        if (err.level == ErrorLevel::WARNING) {
            warningCount++;
        }
    }
    EXPECT_GE(warningCount, 2);  // Au moins evolution et globalGradients
}

#endif  // Fin désactivation - ancien système
