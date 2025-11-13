// test_build.cpp - Tests de validation du build system (Phase 0.2)
#include <gtest/gtest.h>

// Test que la compilation fonctionne
TEST(BuildTest, CompilationSuccess) {
    EXPECT_TRUE(true);
}

// Test que les includes sont accessibles
TEST(BuildTest, IncludesAccessible) {
    // Si ce fichier compile, les includes fonctionnent
    SUCCEED();
}

// Test de sanité basique
TEST(BuildTest, BasicSanity) {
    int expected = 42;
    int actual = 42;
    EXPECT_EQ(expected, actual);
}
