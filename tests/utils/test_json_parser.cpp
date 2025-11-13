// test_json_parser.cpp - Tests pour JsonParser (Phase 1.2)
#include <gtest/gtest.h>
#include "utils/JsonParser.h"

using namespace phenolab;

// Test de parsing d'un float simple
TEST(JsonParserTest, ParseFloat) {
    std::string json = R"({"value": 0.8, "other": 1.5})";
    float value;
    
    EXPECT_TRUE(JsonParser::parseFloat(json, "value", value));
    EXPECT_FLOAT_EQ(value, 0.8f);
    
    EXPECT_TRUE(JsonParser::parseFloat(json, "other", value));
    EXPECT_FLOAT_EQ(value, 1.5f);
}

// Test avec clé non trouvée
TEST(JsonParserTest, ParseFloatNotFound) {
    std::string json = R"({"value": 0.8})";
    float value;
    
    EXPECT_FALSE(JsonParser::parseFloat(json, "missing", value));
}

// Test de recherche de section
TEST(JsonParserTest, FindSection) {
    std::string json = R"({
        "genes": {
            "gene1": {"value": 0.5},
            "gene2": {"value": 0.7}
        }
    })";
    
    std::string genesSection = JsonParser::findSection(json, "genes");
    EXPECT_FALSE(genesSection.empty());
    EXPECT_NE(genesSection.find("gene1"), std::string::npos);
    EXPECT_NE(genesSection.find("gene2"), std::string::npos);
}

// Test de listage des noms de gènes
TEST(JsonParserTest, ListGeneNames) {
    std::string json = R"({
        "genes": {
            "growth_bias": {"value": 0.8},
            "symmetry_factor": {"value": 0.9}
        }
    })";
    
    std::vector<std::string> names = JsonParser::listGeneNames(json);
    EXPECT_EQ(names.size(), 2);
    EXPECT_EQ(names[0], "growth_bias");
    EXPECT_EQ(names[1], "symmetry_factor");
}

// Test de parsing d'un objet gene complet
TEST(JsonParserTest, ParseGeneObject) {
    std::string json = R"({
        "genes": {
            "test_gene": {
                "value": 0.7,
                "mutability": 0.05,
                "frequency": 0.02,
                "minValue": 0.0,
                "maxValue": 1.0
            }
        }
    })";
    
    float value, mutability, frequency, minValue, maxValue;
    EXPECT_TRUE(JsonParser::parseGeneObject(json, "test_gene", value, mutability, frequency, minValue, maxValue));
    
    EXPECT_FLOAT_EQ(value, 0.7f);
    EXPECT_FLOAT_EQ(mutability, 0.05f);
    EXPECT_FLOAT_EQ(frequency, 0.02f);
    EXPECT_FLOAT_EQ(minValue, 0.0f);
    EXPECT_FLOAT_EQ(maxValue, 1.0f);
}

// Test avec gene manquant
TEST(JsonParserTest, ParseGeneObjectNotFound) {
    std::string json = R"({
        "genes": {
            "existing_gene": {"value": 0.5, "mutability": 0.05, "frequency": 0.01, "minValue": 0.0, "maxValue": 1.0}
        }
    })";
    
    float value, mutability, frequency, minValue, maxValue;
    EXPECT_FALSE(JsonParser::parseGeneObject(json, "missing_gene", value, mutability, frequency, minValue, maxValue));
}

// Test avec JSON invalide
TEST(JsonParserTest, InvalidJSON) {
    std::string json = R"(this is not valid json)";
    float value;
    
    EXPECT_FALSE(JsonParser::parseFloat(json, "value", value));
}
