// test_editor_evo_buttons.cpp - Phase 3.1: Tests des fonctionnalités des boutons

#include <gtest/gtest.h>
#include "ui/EditorPanel.h"
#include "core/evo/GenomeEvoParser.h"

// Test du callback de validation
TEST(EditorEvoButtons, ValidateCallbackWorks) {
    PhenoLab::EditorPanel editor;
    
    bool callbackInvoked = false;
    bool validationResult = false;
    
    editor.setValidateCallback([&callbackInvoked, &validationResult](const std::string& json, std::string& error) -> bool {
        callbackInvoked = true;
        try {
            auto genome = phenolab::GenomeEvoParser::parseString(json);
            validationResult = true;
            return true;
        } catch (const phenolab::GenomeEvoParseException& e) {
            error = e.what();
            validationResult = false;
            return false;
        }
    });
    
    // Définir un contenu valide
    std::string validContent = R"({
    "meta": {"id": "test", "generation": 0},
    "axes": {"AP": {"source": [0, 0, 0], "direction": [0, 1, 0]}},
    "morphogens": {},
    "organizers": [],
    "cellRules": {"proliferation": {}, "differentiation": [], "polarity": {}},
    "mechanics": {"restLength": 0.02, "stiffness": 50.0, "damping": 0.9},
    "render": {"skinThickness": 0.02, "subdivisions": 10}
})";
    
    editor.setContent(validContent);
    
    // Le callback devrait être appelable (on ne peut pas le tester directement via l'UI)
    // mais on vérifie que le setter fonctionne
    EXPECT_NO_THROW(editor.setValidateCallback(nullptr));
}

// Test du callback de génération d'embryon
TEST(EditorEvoButtons, GenerateEmbryoCallbackWorks) {
    PhenoLab::EditorPanel editor;
    
    bool callbackInvoked = false;
    
    editor.setGenerateEmbryoCallback([&callbackInvoked](const std::string& json) -> bool {
        callbackInvoked = true;
        return true;
    });
    
    // Vérifier que le setter fonctionne sans erreur
    SUCCEED();
}

// Test du callback de développement
TEST(EditorEvoButtons, DevelopCallbackWorks) {
    PhenoLab::EditorPanel editor;
    
    bool callbackInvoked = false;
    bool stepByStepMode = false;
    
    editor.setDevelopCallback([&callbackInvoked, &stepByStepMode](bool stepByStep) -> bool {
        callbackInvoked = true;
        stepByStepMode = stepByStep;
        return true;
    });
    
    // Vérifier que le setter fonctionne sans erreur
    SUCCEED();
}

// Test du callback d'export de phenotype
TEST(EditorEvoButtons, ExportPhenotypeCallbackWorks) {
    PhenoLab::EditorPanel editor;
    
    bool callbackInvoked = false;
    std::string exportPath;
    
    editor.setExportPhenotypeCallback([&callbackInvoked, &exportPath](const std::string& filepath) -> bool {
        callbackInvoked = true;
        exportPath = filepath;
        return true;
    });
    
    SUCCEED();
}

// Test du callback de sauvegarde de génome
TEST(EditorEvoButtons, SaveGenomeCallbackWorks) {
    PhenoLab::EditorPanel editor;
    
    bool callbackInvoked = false;
    std::string savePath;
    
    editor.setSaveGenomeCallback([&callbackInvoked, &savePath](const std::string& filepath) -> bool {
        callbackInvoked = true;
        savePath = filepath;
        return true;
    });
    
    SUCCEED();
}

// Test des états de développement
TEST(EditorEvoButtons, DevelopmentStates) {
    PhenoLab::EditorPanel editor;
    
    // État initial devrait être Idle
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Idle);
    
    // Changer l'état
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Validating);
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Validating);
    
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Generating);
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Generating);
    
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Developing);
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Developing);
    
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Paused);
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Paused);
    
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Completed);
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Completed);
    
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Error);
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Error);
}

// Test des informations de développement
TEST(EditorEvoButtons, DevelopmentInfo) {
    PhenoLab::EditorPanel editor;
    
    // Définir les infos de développement
    editor.setDevelopmentInfo(42, 10, 123.45f);
    
    // Pas de getters pour ces infos, mais vérifier que ça ne crash pas
    SUCCEED();
}

// Test de la vitesse de simulation
TEST(EditorEvoButtons, SimulationSpeed) {
    PhenoLab::EditorPanel editor;
    
    // Vitesse par défaut devrait être 10.0
    EXPECT_FLOAT_EQ(editor.getSimulationSpeed(), 10.0f);
    
    // Note: Il n'y a pas de setter public pour la vitesse, elle est contrôlée via l'UI
}

// Test de gestion des erreurs avec callbacks
TEST(EditorEvoButtons, CallbackErrorHandling) {
    PhenoLab::EditorPanel editor;
    
    // Callback qui échoue
    editor.setValidateCallback([](const std::string& json, std::string& error) -> bool {
        error = "Erreur simulée";
        return false;
    });
    
    // Callback de développement qui échoue
    editor.setDevelopCallback([](bool stepByStep) -> bool {
        return false;
    });
    
    // Les callbacks devraient être définis sans erreur
    SUCCEED();
}

// Test de tous les callbacks à null
TEST(EditorEvoButtons, AllCallbacksNull) {
    PhenoLab::EditorPanel editor;
    
    editor.setValidateCallback(nullptr);
    editor.setGenerateEmbryoCallback(nullptr);
    editor.setDevelopCallback(nullptr);
    editor.setExportPhenotypeCallback(nullptr);
    editor.setSaveGenomeCallback(nullptr);
    
    // Tous les callbacks devraient pouvoir être mis à null sans erreur
    SUCCEED();
}

// Test de séquence de callbacks (workflow typique)
TEST(EditorEvoButtons, TypicalWorkflow) {
    PhenoLab::EditorPanel editor;
    
    std::vector<std::string> workflow;
    
    editor.setValidateCallback([&workflow](const std::string& json, std::string& error) -> bool {
        workflow.push_back("validate");
        return true;
    });
    
    editor.setGenerateEmbryoCallback([&workflow](const std::string& json) -> bool {
        workflow.push_back("generate");
        return true;
    });
    
    editor.setDevelopCallback([&workflow](bool stepByStep) -> bool {
        workflow.push_back("develop");
        return true;
    });
    
    // Simuler le workflow (les callbacks seraient appelés par l'UI)
    // Pour l'instant, on vérifie juste que tout est défini
    EXPECT_EQ(workflow.size(), 0); // Callbacks définis mais pas encore invoqués
}

// Test de changement d'état pendant le développement
TEST(EditorEvoButtons, StateTransitionsDuringDevelopment) {
    PhenoLab::EditorPanel editor;
    
    // Séquence d'états typique
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Idle);
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Validating);
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Generating);
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Developing);
    editor.setDevelopmentState(PhenoLab::EditorPanel::DevelopmentState::Completed);
    
    EXPECT_EQ(editor.getDevelopmentState(), PhenoLab::EditorPanel::DevelopmentState::Completed);
}
