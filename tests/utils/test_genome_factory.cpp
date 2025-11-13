// test_genome_factory.cpp - Tests d'intégration pour les génomes complets
#include <gtest/gtest.h>
#include "utils/GenomeFactory.h"

using namespace phenolab;

// Test de création du génome Laminaria
TEST(GenomeFactoryTest, CreateLaminariaGenome) {
    Genome laminaria = GenomeFactory::createLaminariaGenome();
    
    // Vérifier que tous les gènes requis existent
    EXPECT_TRUE(laminaria.hasGene("growth_bias"));
    EXPECT_TRUE(laminaria.hasGene("branching_intensity"));
    EXPECT_TRUE(laminaria.hasGene("symmetry_factor"));
    EXPECT_TRUE(laminaria.hasGene("pigment_red"));
    EXPECT_TRUE(laminaria.hasGene("pigment_green"));
    EXPECT_TRUE(laminaria.hasGene("pigment_blue"));
    EXPECT_TRUE(laminaria.hasGene("elasticity"));
    
    // Vérifier les blocs corrélés
    EXPECT_EQ(laminaria.geneBlocks.size(), 5);
    
    // Vérifier les valeurs spécifiques de GENOME.md
    EXPECT_FLOAT_EQ(laminaria.getGene("growth_bias").value, 0.8f);
    EXPECT_FLOAT_EQ(laminaria.getGene("symmetry_factor").value, 0.9f);
}

// Test de création du génome Jellyfish
TEST(GenomeFactoryTest, CreateJellyfishGenome) {
    Genome jellyfish = GenomeFactory::createJellyfishGenome();
    
    // Vérifier que tous les gènes requis existent
    EXPECT_TRUE(jellyfish.hasGene("growth_bias"));
    EXPECT_TRUE(jellyfish.hasGene("symmetry_factor"));
    EXPECT_TRUE(jellyfish.hasGene("opacity"));
    
    // Vérifier les blocs corrélés
    EXPECT_EQ(jellyfish.geneBlocks.size(), 5);
    
    // Vérifier les valeurs spécifiques de GENOME.md
    EXPECT_FLOAT_EQ(jellyfish.getGene("growth_bias").value, 0.7f);
    EXPECT_FLOAT_EQ(jellyfish.getGene("symmetry_factor").value, 0.95f);
    EXPECT_FLOAT_EQ(jellyfish.getGene("opacity").value, 0.4f); // semi-transparente
}

// Test de création du génome minimal
TEST(GenomeFactoryTest, CreateMinimalGenome) {
    Genome minimal = GenomeFactory::createMinimalGenome();
    
    EXPECT_TRUE(minimal.hasGene("growth_bias"));
    EXPECT_TRUE(minimal.hasGene("symmetry_factor"));
    EXPECT_EQ(minimal.geneBlocks.size(), 1);
}

// Test de sérialisation d'un génome complet
TEST(GenomeFactoryTest, SerializeLaminariaGenome) {
    Genome laminaria = GenomeFactory::createLaminariaGenome();
    std::string json = laminaria.serialize();
    
    // Vérifier que le JSON contient les gènes principaux
    EXPECT_NE(json.find("growth_bias"), std::string::npos);
    EXPECT_NE(json.find("branching_intensity"), std::string::npos);
    EXPECT_NE(json.find("pigment_red"), std::string::npos);
    EXPECT_NE(json.find("elasticity"), std::string::npos);
    
    // Vérifier format JSON valide (présence des accolades)
    EXPECT_NE(json.find("{"), std::string::npos);
    EXPECT_NE(json.find("}"), std::string::npos);
}

// Test de mutation d'un génome complet
TEST(GenomeFactoryTest, MutateLaminariaGenome) {
    Genome laminaria = GenomeFactory::createLaminariaGenome();
    
    float originalGrowthBias = laminaria.getGene("growth_bias").value;
    float originalSymmetry = laminaria.getGene("symmetry_factor").value;
    
    std::mt19937 rng(42);
    laminaria.mutateChild(rng);
    
    // Au moins un des gènes devrait avoir changé (statistiquement très probable)
    // Mais on vérifie surtout que les limites sont respectées
    EXPECT_GE(laminaria.getGene("growth_bias").value, 0.0f);
    EXPECT_LE(laminaria.getGene("growth_bias").value, 1.0f);
    EXPECT_GE(laminaria.getGene("symmetry_factor").value, 0.0f);
    EXPECT_LE(laminaria.getGene("symmetry_factor").value, 1.0f);
}

// Test de crossover entre deux génomes complets
TEST(GenomeFactoryTest, CrossoverGenomes) {
    Genome laminaria = GenomeFactory::createLaminariaGenome();
    Genome jellyfish = GenomeFactory::createJellyfishGenome();
    
    std::mt19937 rng(123);
    Genome hybrid = laminaria.crossover(jellyfish, rng);
    
    // L'hybride doit avoir tous les gènes de laminaria (parent1)
    EXPECT_TRUE(hybrid.hasGene("growth_bias"));
    EXPECT_TRUE(hybrid.hasGene("symmetry_factor"));
    EXPECT_TRUE(hybrid.hasGene("pigment_red"));
    
    // Les valeurs doivent être dans les limites
    EXPECT_GE(hybrid.getGene("growth_bias").value, 0.0f);
    EXPECT_LE(hybrid.getGene("growth_bias").value, 1.0f);
}

// Test de validation d'un génome complet
TEST(GenomeFactoryTest, ValidateGenome) {
    Genome laminaria = GenomeFactory::createLaminariaGenome();
    
    // Forcer des valeurs hors limites
    laminaria.getGene("growth_bias").value = 2.0f;
    laminaria.getGene("pigment_red").value = -1.0f;
    
    laminaria.validate();
    
    // Vérifier le clamping
    EXPECT_FLOAT_EQ(laminaria.getGene("growth_bias").value, 1.0f);
    EXPECT_FLOAT_EQ(laminaria.getGene("pigment_red").value, 0.0f);
}
