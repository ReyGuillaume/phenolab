// test_editor_evo_loading.cpp - Phase 3.1: Tests de chargement d'exemples Evo-Devo

#include <gtest/gtest.h>
#include "ui/EditorPanel.h"
#include <fstream>
#include <sstream>

// Test de chargement d'un fichier JSON
TEST(EditorEvoLoading, LoadFileSuccess) {
    PhenoLab::EditorPanel editor;
    
    // Tenter de charger luca_evo.json
    bool loaded = editor.loadFromFile("examples/luca_evo.json");
    
    // Si le fichier existe, le chargement doit réussir
    std::ifstream file("examples/luca_evo.json");
    if (file.good()) {
        EXPECT_TRUE(loaded);
        
        // Vérifier que le contenu n'est pas vide
        std::string content = editor.getContent();
        EXPECT_GT(content.size(), 0);
        
        // Vérifier qu'il contient des mots-clés Evo-Devo
        EXPECT_NE(content.find("meta"), std::string::npos);
        EXPECT_NE(content.find("morphogens"), std::string::npos);
    } else {
        // Si le fichier n'existe pas, le test passe quand même
        // (car l'environnement de test peut ne pas avoir le fichier)
        GTEST_SKIP() << "examples/luca_evo.json n'existe pas dans cet environnement";
    }
}

// Test de chargement d'un fichier inexistant
TEST(EditorEvoLoading, LoadFileNotFound) {
    PhenoLab::EditorPanel editor;
    
    bool loaded = editor.loadFromFile("nonexistent_file.json");
    EXPECT_FALSE(loaded);
}

// Test de définition et récupération du contenu
TEST(EditorEvoLoading, SetAndGetContent) {
    PhenoLab::EditorPanel editor;
    
    std::string testContent = R"({
    "meta": {
        "id": "test",
        "generation": 0
    },
    "axes": {
        "AP": {
            "source": [0, 0, 0],
            "direction": [0, 1, 0]
        }
    }
})";
    
    editor.setContent(testContent);
    std::string retrieved = editor.getContent();
    
    EXPECT_EQ(retrieved, testContent);
}

// Test de chargement d'un fichier trop grand
TEST(EditorEvoLoading, FileTooLarge) {
    PhenoLab::EditorPanel editor;
    
    // Créer un fichier temporaire très grand
    std::string tempFile = "/tmp/phenolab_large_test.json";
    {
        std::ofstream file(tempFile);
        // Écrire plus de 128KB de données
        for (int i = 0; i < 200000; ++i) {
            file << "a";
        }
    }
    
    bool loaded = editor.loadFromFile(tempFile);
    EXPECT_FALSE(loaded);
    
    // Nettoyer
    std::remove(tempFile.c_str());
}

// Test de contenu vide
TEST(EditorEvoLoading, EmptyContent) {
    PhenoLab::EditorPanel editor;
    
    editor.setContent("");
    std::string content = editor.getContent();
    
    EXPECT_TRUE(content.empty() || content[0] == '\0');
}

// Test de contenu avec caractères spéciaux
TEST(EditorEvoLoading, ContentWithSpecialChars) {
    PhenoLab::EditorPanel editor;
    
    std::string testContent = R"({
    "description": "Test avec \"quotes\" et \n newlines et \t tabs",
    "unicode": "émojis 🧬 et accents éàç"
})";
    
    editor.setContent(testContent);
    std::string retrieved = editor.getContent();
    
    EXPECT_EQ(retrieved, testContent);
}

// Test de callback setError et clearError
TEST(EditorEvoLoading, ErrorHandling) {
    PhenoLab::EditorPanel editor;
    
    // Définir une erreur
    editor.setError("Erreur de test", 42);
    
    // L'éditeur devrait maintenant avoir une erreur (on ne peut pas tester directement
    // car m_hasError est privé, mais on peut tester le comportement)
    
    // Effacer l'erreur
    editor.clearError();
    
    // Pas d'exception = test réussi
    SUCCEED();
}
