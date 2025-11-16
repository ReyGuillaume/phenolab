# src/biology/

Ce répertoire contient les concepts biologiques fondamentaux du système Evo-Devo.

## Contenu

### Cell
**Fichiers**: `Cell.h`, `Cell.cpp`

Représente une cellule dans l'embryon :
- **Type cellulaire** : stem, differentiated, fin_cell, etc.
- **Position 3D** : coordonnées dans l'espace embryonnaire
- **État génétique** : gènes actifs/inactifs
- **Récepteurs morphogènes** : concentrations locales
- **Méthodes** :
  - `canDivide()` : vérifier si la cellule peut se diviser
  - `shouldDifferentiate()` : évaluer si différenciation nécessaire
  - `divide()` : créer cellule fille
  - `differentiate()` : changer de type
- **Mécanique** : connections, forces, vélocité

### Morphogen
**Fichiers**: `Morphogen.h`, `Morphogen.cpp`

Substance chimique diffusant dans l'embryon :
- **Nom** : identifiant du morphogène
- **Concentration** : map<Cell*, float> pour stockage spatial
- **Paramètres** :
  - `diffusion` : vitesse de diffusion
  - `decay` : taux de dégradation
  - `production` : taux de production
- **Méthodes** :
  - `diffuse()` : propager la concentration
  - `decay()` : appliquer la dégradation
  - `produceAt(Cell*, float)` : produire à une position

### MeshGenerator
**Fichiers**: `MeshGenerator.h`, `MeshGenerator.cpp`

Convertit un embryon en géométrie 3D :
- **Entrée** : Embryo + GenomeEvo
- **Sortie** : Phenotype
- **Algorithmes** :
  - Metaball / Marching cubes
  - Génération de surface depuis points cellulaires
  - Subdivision adaptative
- **Rendu** :
  - Couleurs selon types cellulaires
  - Épaisseur/texture selon différenciation
  - Calcul de normales et tangentes

## Concepts biologiques

### Morphogenèse
Les morphogènes créent des gradients de concentration qui influencent le développement cellulaire, similaire aux processus biologiques réels (ex: gradient BMP, Sonic Hedgehog).

### Différenciation
Les cellules changent de type en fonction des signaux morphogénétiques, permettant l'émergence de structures spécialisées.

### Polarité
Les axes embryonnaires (AP, DV, LR) guident l'orientation de la croissance et des divisions.

## Dépendances

- `src/core/BasicTypes.h` : Vec3, Color
- `src/core/Phenotype.h` : sortie géométrique
- `src/core/evo/` : GenomeEvo, Embryo

## Phase de développement

Ces classes seront implémentées dans la **Phase 2** de la roadmap Evo-Devo.
