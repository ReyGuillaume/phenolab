# src/core/evo/

Ce répertoire contient les classes principales du système Evo-Devo de PhenoLab.

## Contenu

### GenomeEvo
**Fichiers**: `GenomeEvo.h`, `GenomeEvo.cpp`

Représente le génome Evo-Devo complet :
- Morphogènes (diffusion, decay, production)
- Organisateurs (sources, puits, gradients)
- Règles cellulaires (prolifération, différenciation, polarité)
- Paramètres mécaniques et de rendu
- Métadonnées (id, génération, parents)

### GenomeEvoParser
**Fichiers**: `GenomeEvoParser.h`, `GenomeEvoParser.cpp`

Parser robuste pour charger des génomes depuis JSON :
- Parsing avec validation
- Messages d'erreur détaillés
- Support de valeurs par défaut
- Gestion des erreurs de syntaxe

### Embryo
**Fichiers**: `Embryo.h`, `Embryo.cpp`

Structure représentant un organisme en développement :
- Grille/graph de cellules
- Morphogènes actifs
- Horloge de développement
- Queries spatiales (voisins, radius)

### DeveloperEvo
**Fichiers**: `DeveloperEvo.h`, `DeveloperEvo.cpp`

Moteur de développement transformant un génome en phénotype :
- Initialisation de l'embryon
- Boucle de simulation (diffusion, prolifération, différenciation, mécanique)
- Génération du Phenotype final
- Logs et gestion d'erreurs

## Dépendances

- `src/biology/` : Cell, Morphogen
- `src/core/Phenotype.h` : sortie du développement
- `nlohmann/json` : parsing JSON

## Phase de développement

Ces classes seront implémentées dans la **Phase 2** de la roadmap Evo-Devo.
