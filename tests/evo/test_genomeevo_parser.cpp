#include <gtest/gtest.h>
#include "core/evo/GenomeEvoParser.h"
#include <fstream>

using namespace phenolab;

// Test: Parse luca_evo.json
TEST(GenomeEvoParser, ParseLucaEvoJson) {
    std::string filepath = "../examples/luca_evo.json";  // Relative to build/tests/
    
    GenomeEvo genome;
    ASSERT_NO_THROW({
        genome = GenomeEvoParser::parseFile(filepath);
    }) << "Failed to parse luca_evo.json";
    
    // Verify basic structure
    EXPECT_EQ(genome.meta.id, "luca_v1");
    EXPECT_EQ(genome.meta.generation, 0);
}

// Test: luca_evo.json has morphogens
TEST(GenomeEvoParser, LucaEvoHasMorphogens) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    EXPECT_GT(genome.morphogens.size(), 0);
    EXPECT_TRUE(genome.morphogens.find("A") != genome.morphogens.end());
}

// Test: luca_evo.json has organizers
TEST(GenomeEvoParser, LucaEvoHasOrganizers) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    EXPECT_GT(genome.organizers.size(), 0);
}

// Test: luca_evo.json has cell rules
TEST(GenomeEvoParser, LucaEvoHasCellRules) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    EXPECT_FALSE(genome.cellRules.proliferation.morphogen.empty());
    EXPECT_EQ(genome.cellRules.polarity.axis, "AP");
}

// Test: luca_evo.json has render params
TEST(GenomeEvoParser, LucaEvoHasRenderParams) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    EXPECT_GT(genome.render.colors.size(), 0);
    EXPECT_TRUE(genome.render.colors.find("stem") != genome.render.colors.end());
}

// Test: luca_evo.json is valid
TEST(GenomeEvoParser, LucaEvoIsValid) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    std::string errorMsg;
    EXPECT_TRUE(genome.validate(errorMsg)) << "Validation error: " << errorMsg;
}

// Test: Parser validation result
TEST(GenomeEvoParser, ValidationResult) {
    GenomeEvo genome = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    auto result = GenomeEvoParser::validate(genome);
    EXPECT_TRUE(result.valid);
    EXPECT_TRUE(result.errorMessage.empty());
}

// Test: Parse from string
TEST(GenomeEvoParser, ParseFromString) {
    std::string jsonStr = R"({
        "meta": {"id": "test", "generation": 0},
        "axes": {
            "AP": {"direction": [0, 1, 0]},
            "DV": {"direction": [0, 0, 1]},
            "LR": {"direction": [1, 0, 0]}
        },
        "morphogens": {
            "A": {"diffusion": 0.5, "decay": 0.02}
        },
        "organizers": [],
        "cellRules": {
            "proliferation": {"morphogen": "A", "threshold": 0.3, "rate": 0.05},
            "polarity": {"axis": "AP", "sensitivity": 0.8}
        },
        "mechanics": {
            "restLength": 0.02, "stiffness": 50.0, "damping": 0.9
        },
        "render": {
            "skinThickness": 0.02, "subdivisions": 12,
            "colors": {"stem": [0.8, 0.8, 0.8]}
        }
    })";
    
    GenomeEvo genome;
    ASSERT_NO_THROW({
        genome = GenomeEvoParser::parseString(jsonStr);
    });
    
    EXPECT_EQ(genome.meta.id, "test");
}

// Test: Invalid JSON throws exception
TEST(GenomeEvoParser, InvalidJsonThrows) {
    std::string invalidJson = "{invalid json}";
    
    EXPECT_THROW({
        GenomeEvoParser::parseString(invalidJson);
    }, GenomeEvoParseException);
}

// Test: Missing required field throws exception
TEST(GenomeEvoParser, MissingRequiredFieldThrows) {
    std::string jsonStr = R"({
        "meta": {"id": "test", "generation": 0}
    })";
    
    EXPECT_THROW({
        GenomeEvoParser::parseString(jsonStr);
    }, GenomeEvoParseException);
}

// Test: Invalid morphogen reference throws
TEST(GenomeEvoParser, InvalidMorphogenReferenceThrows) {
    std::string jsonStr = R"({
        "meta": {"id": "test", "generation": 0},
        "axes": {
            "AP": {"direction": [0, 1, 0]},
            "DV": {"direction": [0, 0, 1]},
            "LR": {"direction": [1, 0, 0]}
        },
        "morphogens": {
            "A": {"diffusion": 0.5, "decay": 0.02}
        },
        "organizers": [
            {"type": "source", "morphogen": "NonExistent", "pos": [0, 0, 0], "rate": 1.0, "radius": 0.2}
        ],
        "cellRules": {
            "proliferation": {"morphogen": "A", "threshold": 0.3, "rate": 0.05},
            "polarity": {"axis": "AP", "sensitivity": 0.8}
        },
        "mechanics": {
            "restLength": 0.02, "stiffness": 50.0, "damping": 0.9
        },
        "render": {
            "skinThickness": 0.02, "subdivisions": 12,
            "colors": {"stem": [0.8, 0.8, 0.8]}
        }
    })";
    
    EXPECT_THROW({
        GenomeEvoParser::parseString(jsonStr);
    }, GenomeEvoParseException);
}

// Test: Invalid numeric value throws
TEST(GenomeEvoParser, InvalidNumericValueThrows) {
    std::string jsonStr = R"({
        "meta": {"id": "test", "generation": 0},
        "axes": {
            "AP": {"direction": [0, 1, 0]},
            "DV": {"direction": [0, 0, 1]},
            "LR": {"direction": [1, 0, 0]}
        },
        "morphogens": {
            "A": {"diffusion": 1.5, "decay": 0.02}
        },
        "organizers": [],
        "cellRules": {
            "proliferation": {"morphogen": "A", "threshold": 0.3, "rate": 0.05},
            "polarity": {"axis": "AP", "sensitivity": 0.8}
        },
        "mechanics": {
            "restLength": 0.02, "stiffness": 50.0, "damping": 0.9
        },
        "render": {
            "skinThickness": 0.02, "subdivisions": 12,
            "colors": {"stem": [0.8, 0.8, 0.8]}
        }
    })";
    
    EXPECT_THROW({
        GenomeEvoParser::parseString(jsonStr);
    }, GenomeEvoParseException);
}

// Test: File not found throws exception
TEST(GenomeEvoParser, FileNotFoundThrows) {
    EXPECT_THROW({
        GenomeEvoParser::parseFile("nonexistent_file.json");
    }, GenomeEvoParseException);
}

// Test: Parse and validate luca.json (old format - should work for now)
TEST(GenomeEvoParser, ParseOldLucaJson) {
    // This test verifies we can handle the old luca.json format
    // (though it may not be fully Evo-Devo compliant)
    std::string filepath = "../examples/luca.json";
    
    // Check if file exists
    std::ifstream file(filepath);
    if (!file.good()) {
        GTEST_SKIP() << "examples/luca.json not found";
    }
    
    // Try to parse - may throw if old format is incompatible
    try {
        GenomeEvo genome = GenomeEvoParser::parseFile(filepath);
        // If it parses, verify basic structure
        EXPECT_FALSE(genome.meta.id.empty());
    } catch (const GenomeEvoParseException& e) {
        // Expected if old format is incompatible
        EXPECT_NE(std::string(e.what()).find("meta"), std::string::npos);
    }
}

// Test: Round-trip through parser
TEST(GenomeEvoParser, RoundTripThroughParser) {
    GenomeEvo original = GenomeEvoParser::parseFile("../examples/luca_evo.json");
    
    // Serialize to JSON
    nlohmann::json j = original.toJson();
    
    // Parse back
    GenomeEvo restored = GenomeEvoParser::parse(j);
    
    // Should be valid
    std::string errorMsg;
    EXPECT_TRUE(restored.validate(errorMsg)) << "Error: " << errorMsg;
    
    // Should have same structure
    EXPECT_EQ(restored.meta.id, original.meta.id);
    EXPECT_EQ(restored.morphogens.size(), original.morphogens.size());
}

// Test: Error message contains useful information
TEST(GenomeEvoParser, ErrorMessageIsUseful) {
    std::string jsonStr = R"({
        "meta": {"id": "", "generation": 0},
        "axes": {
            "AP": {"direction": [0, 1, 0]},
            "DV": {"direction": [0, 0, 1]},
            "LR": {"direction": [1, 0, 0]}
        },
        "morphogens": {
            "A": {"diffusion": 0.5, "decay": 0.02}
        },
        "organizers": [],
        "cellRules": {
            "proliferation": {"morphogen": "A", "threshold": 0.3, "rate": 0.05},
            "polarity": {"axis": "AP", "sensitivity": 0.8}
        },
        "mechanics": {
            "restLength": 0.02, "stiffness": 50.0, "damping": 0.9
        },
        "render": {
            "skinThickness": 0.02, "subdivisions": 12,
            "colors": {"stem": [0.8, 0.8, 0.8]}
        }
    })";
    
    try {
        GenomeEvoParser::parseString(jsonStr);
        FAIL() << "Expected GenomeEvoParseException";
    } catch (const GenomeEvoParseException& e) {
        std::string msg = e.what();
        EXPECT_NE(msg.find("id"), std::string::npos);
    }
}
