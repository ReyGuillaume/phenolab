/**
 * @file test_genome_validator.cpp
 * @brief DEPRECATED - Tests unitaires pour GenomeValidator (ancien système)
 * Phase 1.1 - Migration vers système Evo-Devo
 */

#if 0  // Désactivé - ancien système

#include <gtest/gtest.h>
// #include "core/GenomeValidator.h"  // Fichier supprimé
// #include "core/Genome.h"  // Fichier supprimé

using namespace PhenoLab;

// ========================================
// Tests validation réussie
// ========================================

TEST(GenomeValidatorTest, ValidGenomeNoErrors) {
    Genome g;
    g.meta.id = "valid_test";
    g.meta.generation = 0;
    g.meta.lineage = {};
    
    // Spine valide
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.15});
    s.nodes.push_back(SpineNode{{0, 2, 0}, 0.2});
    s.physicalConstraints = PhysicalConstraints{0.5, 0.4, 30.0, 0.8};
    g.spines.push_back(s);
    
    // Organizer valide
    Organizer org;
    org.id = "org1";
    org.position = {0, 0.5, 0};
    org.radius = 0.3;
    org.intensity = 1.0;
    g.organizers.push_back(org);
    
    // Attachment valide
    Attachment att;
    att.id = "att1";
    att.type = "planar";
    att.parentNode = 1; // existe dans spine1
    att.size = {0.2, 0.2};
    att.physicalConstraints = PhysicalConstraints{0.3, 0.5, 45.0, 0.6};
    g.attachments.push_back(att);
    
    // CorrelatedBlock valide
    CorrelatedBlock cb;
    cb.id = 1;
    cb.members = {"spine1", "organizers[0]"};
    cb.mutationCoupling = 0.7;
    g.correlatedBlocks.push_back(cb);
    
    // MultiScale valide
    g.multiScale.macro = {"spine1"};
    g.multiScale.meso = {"organizers[0]"};
    g.multiScale.micro = {"attachments[0]"};
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_TRUE(report.isValid());
    EXPECT_FALSE(report.hasErrors());
    EXPECT_EQ(report.errorCount(), 0);
}

// ========================================
// Tests erreurs Spine
// ========================================

TEST(GenomeValidatorTest, SpineEmptyId) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = ""; // ID vide
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    EXPECT_GT(report.errorCount(), 0);
    
    // Vérifier message d'erreur
    bool foundError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("spines[0].id") != std::string::npos &&
            issue.message.find("cannot be empty") != std::string::npos) {
            foundError = true;
            break;
        }
    }
    EXPECT_TRUE(foundError);
}

TEST(GenomeValidatorTest, SpineDuplicateId) {
    Genome g;
    g.meta.id = "test";
    
    Spine s1;
    s1.id = "spine1";
    s1.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    g.spines.push_back(s1);
    
    Spine s2;
    s2.id = "spine1"; // Duplicate
    s2.nodes.push_back(SpineNode{{1, 0, 0}, 0.1});
    g.spines.push_back(s2);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundDuplicateError = false;
    for (const auto& issue : report.issues) {
        if (issue.message.find("Duplicate spine ID") != std::string::npos) {
            foundDuplicateError = true;
            break;
        }
    }
    EXPECT_TRUE(foundDuplicateError);
}

TEST(GenomeValidatorTest, SpineNegativeRadius) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, -0.1}); // radius négatif
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundRadiusError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("radius") != std::string::npos &&
            issue.message.find("Negative radius") != std::string::npos) {
            foundRadiusError = true;
            break;
        }
    }
    EXPECT_TRUE(foundRadiusError);
}

TEST(GenomeValidatorTest, SpineNoNodes) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    // Pas de nodes
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundNoNodesError = false;
    for (const auto& issue : report.issues) {
        if (issue.message.find("has no nodes") != std::string::npos) {
            foundNoNodesError = true;
            break;
        }
    }
    EXPECT_TRUE(foundNoNodesError);
}

// ========================================
// Tests erreurs Attachment
// ========================================

TEST(GenomeValidatorTest, AttachmentInvalidParentNodeNegative) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.1});
    g.spines.push_back(s);
    
    Attachment att;
    att.id = "att1";
    att.parentNode = -5; // négatif
    att.size = {0.2, 0.2};
    g.attachments.push_back(att);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundParentNodeError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("parentNode") != std::string::npos &&
            issue.message.find("Invalid parent node index") != std::string::npos) {
            foundParentNodeError = true;
            break;
        }
    }
    EXPECT_TRUE(foundParentNodeError);
}

TEST(GenomeValidatorTest, AttachmentParentNodeOutOfBounds) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.nodes.push_back(SpineNode{{0, 1, 0}, 0.1});
    g.spines.push_back(s); // 2 nodes: indices 0,1 valides
    
    Attachment att;
    att.id = "att1";
    att.parentNode = 5; // > node count
    att.size = {0.2, 0.2};
    g.attachments.push_back(att);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundOutOfBoundsError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("parentNode") != std::string::npos &&
            issue.message.find("exceeds node count") != std::string::npos) {
            foundOutOfBoundsError = true;
            break;
        }
    }
    EXPECT_TRUE(foundOutOfBoundsError);
}

TEST(GenomeValidatorTest, AttachmentNoSpines) {
    Genome g;
    g.meta.id = "test";
    // Pas de spines
    
    Attachment att;
    att.id = "att1";
    att.parentNode = 0;
    att.size = {0.2, 0.2};
    g.attachments.push_back(att);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundNoSpinesError = false;
    for (const auto& issue : report.issues) {
        if (issue.message.find("no spines defined") != std::string::npos) {
            foundNoSpinesError = true;
            break;
        }
    }
    EXPECT_TRUE(foundNoSpinesError);
}

TEST(GenomeValidatorTest, AttachmentNegativeSize) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    g.spines.push_back(s);
    
    Attachment att;
    att.id = "att1";
    att.parentNode = 0;
    att.size = {-0.1, 0.2}; // dimension négative
    g.attachments.push_back(att);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundSizeError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("size") != std::string::npos &&
            issue.message.find("must be positive") != std::string::npos) {
            foundSizeError = true;
            break;
        }
    }
    EXPECT_TRUE(foundSizeError);
}

// ========================================
// Tests erreurs Organizer
// ========================================

TEST(GenomeValidatorTest, OrganizerNegativeRadius) {
    Genome g;
    g.meta.id = "test";
    
    Organizer org;
    org.id = "org1";
    org.position = {0, 0, 0};
    org.radius = -0.5; // négatif
    org.intensity = 1.0;
    g.organizers.push_back(org);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundRadiusError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("radius") != std::string::npos &&
            issue.message.find("must be positive") != std::string::npos) {
            foundRadiusError = true;
            break;
        }
    }
    EXPECT_TRUE(foundRadiusError);
}

// ========================================
// Tests erreurs CorrelatedBlock
// ========================================

TEST(GenomeValidatorTest, CorrelatedBlockInvalidReference) {
    Genome g;
    g.meta.id = "test";
    
    CorrelatedBlock cb;
    cb.id = 1;
    cb.members = {"nonexistent_spine", "invalid_ref"}; // références invalides
    cb.mutationCoupling = 0.5;
    g.correlatedBlocks.push_back(cb);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundRefError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("members") != std::string::npos &&
            issue.message.find("Invalid reference") != std::string::npos) {
            foundRefError = true;
            break;
        }
    }
    EXPECT_TRUE(foundRefError);
}

TEST(GenomeValidatorTest, CorrelatedBlockMutationCouplingOutOfRange) {
    Genome g;
    g.meta.id = "test";
    
    CorrelatedBlock cb;
    cb.id = 1;
    cb.members = {};
    cb.mutationCoupling = 1.5; // > 1
    g.correlatedBlocks.push_back(cb);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundCouplingError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("mutationCoupling") != std::string::npos &&
            issue.message.find("must be in [0, 1]") != std::string::npos) {
            foundCouplingError = true;
            break;
        }
    }
    EXPECT_TRUE(foundCouplingError);
}

// ========================================
// Tests erreurs PhysicalConstraints
// ========================================

TEST(GenomeValidatorTest, PhysicalConstraintsRigidityOutOfRange) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.physicalConstraints.rigidity = 1.5; // > 1
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundRigidityError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("rigidity") != std::string::npos &&
            issue.message.find("must be in [0, 1]") != std::string::npos) {
            foundRigidityError = true;
            break;
        }
    }
    EXPECT_TRUE(foundRigidityError);
}

TEST(GenomeValidatorTest, PhysicalConstraintsElasticityOutOfRange) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.physicalConstraints.elasticity = -0.2; // < 0
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundElasticityError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("elasticity") != std::string::npos &&
            issue.message.find("must be in [0, 1]") != std::string::npos) {
            foundElasticityError = true;
            break;
        }
    }
    EXPECT_TRUE(foundElasticityError);
}

TEST(GenomeValidatorTest, PhysicalConstraintsHighCombinedValue) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    s.physicalConstraints.rigidity = 0.9;
    s.physicalConstraints.elasticity = 0.8; // sum = 1.7 > 1.5
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    // Devrait être valide mais avec warning
    EXPECT_TRUE(report.isValid());
    EXPECT_TRUE(report.hasWarnings());
    
    bool foundCombinedWarning = false;
    for (const auto& issue : report.issues) {
        if (issue.level == ErrorLevel::WARNING &&
            issue.message.find("combined rigidity + elasticity") != std::string::npos) {
            foundCombinedWarning = true;
            break;
        }
    }
    EXPECT_TRUE(foundCombinedWarning);
}

TEST(GenomeValidatorTest, PhysicalConstraintsMaxBendAngleOutOfRange) {
    Genome g;
    g.meta.id = "test";
    
    Attachment att;
    att.id = "att1";
    att.parentNode = 0;
    att.size = {0.2, 0.2};
    att.physicalConstraints.maxBendAngle = 200.0; // > 180
    g.attachments.push_back(att);
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.1});
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    
    bool foundBendAngleError = false;
    for (const auto& issue : report.issues) {
        if (issue.field.find("maxBendAngle") != std::string::npos &&
            issue.message.find("must be in [0, 180]") != std::string::npos) {
            foundBendAngleError = true;
            break;
        }
    }
    EXPECT_TRUE(foundBendAngleError);
}

// ========================================
// Tests warnings
// ========================================

TEST(GenomeValidatorTest, SpineVerySmallRadius) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.0005}); // très petit radius
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_TRUE(report.isValid()); // Pas d'erreur
    EXPECT_TRUE(report.hasWarnings()); // Mais warning
    
    bool foundSmallRadiusWarning = false;
    for (const auto& issue : report.issues) {
        if (issue.level == ErrorLevel::WARNING &&
            issue.field.find("radius") != std::string::npos &&
            issue.message.find("Very small radius") != std::string::npos) {
            foundSmallRadiusWarning = true;
            break;
        }
    }
    EXPECT_TRUE(foundSmallRadiusWarning);
}

TEST(GenomeValidatorTest, MultipleIssuesReported) {
    Genome g;
    g.meta.id = "test";
    
    // Plusieurs erreurs
    Spine s1;
    s1.id = ""; // ID vide
    g.spines.push_back(s1);
    
    Attachment att;
    att.id = "att1";
    att.parentNode = -1; // négatif
    att.size = {-0.1, 0.2}; // size invalide
    g.attachments.push_back(att);
    
    Organizer org;
    org.id = "org1";
    org.radius = 0.0; // radius <= 0
    g.organizers.push_back(org);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    EXPECT_GE(report.errorCount(), 4); // Au moins 4 erreurs
}

// ========================================
// Tests ValidationReport helpers
// ========================================

TEST(GenomeValidatorTest, ValidationReportHelpers) {
    Genome g;
    g.meta.id = "test";
    
    Spine s;
    s.id = "spine1";
    s.nodes.push_back(SpineNode{{0, 0, 0}, 0.0005}); // warning
    s.physicalConstraints.rigidity = 1.5; // error
    g.spines.push_back(s);
    
    ValidationReport report = GenomeValidator::validateGenome(g);
    
    EXPECT_FALSE(report.isValid());
    EXPECT_TRUE(report.hasErrors());
    EXPECT_TRUE(report.hasWarnings());
    EXPECT_GT(report.errorCount(), 0);
    EXPECT_GT(report.warningCount(), 0);
}

#endif  // Fin désactivation - ancien système
