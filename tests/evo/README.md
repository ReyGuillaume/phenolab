# tests/evo/

Ce répertoire contient les tests unitaires pour le système Evo-Devo de PhenoLab.

## Organisation des tests

### Tests GenomeEvo (Phase 2.1)
- `test_genomeevo_structures.cpp` : création et accès aux structures
- `test_genomeevo_validation.cpp` : validation (références, valeurs, cycles)
- `test_genomeevo_serialization.cpp` : toJson() et fromJson()
- `test_genomeevo_parser.cpp` : parsing de luca.json

### Tests biologiques (Phase 2.2)
- `test_cell.cpp` : création, division, différenciation
- `test_morphogen.cpp` : diffusion, decay sur grille
- `test_embryo_init.cpp` : initialisation depuis GenomeEvo
- `test_embryo_step.cpp` : vérification des steps de simulation
- `test_spatial_queries.cpp` : getNeighbors(), getCellsInRadius()

### Tests DeveloperEvo (Phase 2.3)
- `test_developerevo_init.cpp` : initialisation correcte
- `test_developerevo_diffusion.cpp` : diffusion des morphogènes
- `test_developerevo_proliferation.cpp` : division cellulaire
- `test_developerevo_differentiation.cpp` : changement de type
- `test_developerevo_mechanics.cpp` : forces et stabilité
- `test_developerevo_complete.cpp` : développement complet → Phenotype

### Tests MeshGenerator (Phase 2.4)
- `test_meshgenerator_simple.cpp` : embryon minimal → Phenotype
- `test_meshgenerator_complex.cpp` : embryon complexe
- `test_meshgenerator_colors.cpp` : types cellulaires → couleurs
- `test_meshgenerator_normals.cpp` : calcul des normales
- `test_phenotype_integration.cpp` : compatibilité MeshBuilder/GLMesh

## Conventions de test

### Nommage
- Fichiers : `test_<module>.cpp`
- Test cases : `TEST(<ModuleName>Test, <TestDescription>)`

### Structure
```cpp
#include <gtest/gtest.h>
#include "biology/Cell.h"

TEST(CellTest, DefaultConstruction) {
    Cell cell;
    EXPECT_EQ(cell.getType(), CellType::Stem);
    EXPECT_EQ(cell.getPosition(), Vec3(0, 0, 0));
}
```

### Assertions
- `EXPECT_*` : le test continue même si l'assertion échoue
- `ASSERT_*` : le test s'arrête si l'assertion échoue
- Utiliser `ASSERT_*` pour les conditions préalables
- Utiliser `EXPECT_*` pour les vérifications principales

## Exécution des tests

```bash
cd build
make -j8
./tests/phenolab-tests
```

### Exécuter un test spécifique
```bash
./tests/phenolab-tests --gtest_filter=CellTest.DefaultConstruction
```

### Voir tous les tests disponibles
```bash
./tests/phenolab-tests --gtest_list_tests
```

## Dépendances

- Google Test (gtest/gmock)
- Modules testés : `src/core/evo/`, `src/biology/`

## Phase de développement

Ces tests seront créés au fur et à mesure de l'implémentation dans les **Phases 2.1 à 2.4** de la roadmap.
