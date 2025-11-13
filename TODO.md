# PhenoLab — Roadmap de développement

Ce fichier contient la roadmap détaillée du projet PhenoLab, découpée en phases numérotées.
Chaque phase indique les tâches attendues et une spécification de tests unitaires / d'intégration à implémenter pour valider la fonctionnalité.

---

## Phase 0 : Configuration initiale et infastructure

### 0.1 Structure et build system
- [x] Créer l'arborescence complète du projet
  - [x] Dossiers `src/` (core, biology, developer, renderer, utils) - headers (.h) colocalisés avec .cpp
  - [x] Dossiers `examples/`, `assets/`, `tests/` (structure miroir)
- [x] Ajouter un système de build minimal (CMakeLists)
  - [x] Cible `phenolab-core` (bibliothèque)
  - [x] Cible `phenolab-app` (exécutable minimal CLI/GUI)

**Tests Phase 0.1 :**
- ✅ Test compilation : le projet configure et compile en Debug sans erreurs (cible minimale : `phenolab-core`)
- ✅ Test dossier : tous les dossiers listés existent

### 0.2 Framework de tests et CI
- [x] Intégrer Google Test (ou Catch2)
- [x] Ajouter cible `tests` et exemples de tests
- [x] Pipeline CI minimal (GitHub Actions) pour compilation + tests

**Tests Phase 0.2 :**
- ✅ Test runner : exécuter `ctest` ou l'exécutable de tests avec succès (7 tests passent)
- ✅ Test CI : workflow GitHub Actions qui lance la compilation et les tests (`.github/workflows/ci.yml` créé)

---

## Phase 1 : Modèle de génome (Genome)

Objectif : formaliser `Genome`, `Gene`, `GeneBlock` en C++ et fournir parsing/serialization JSON et API simple.

### 1.1 Structures et API de base
- [x] Implémenter `Gene`, `GeneBlock`, `Genome` (conserver signature et champs indiqués dans `GENOME.md`)
- [x] Méthodes : `mutateChild(rng)`, `crossover(const Genome&, rng)`, `serialize()`, `deserialize()`
- [x] Valeurs par défaut et validation (min/max pour chaque gene)

**Tests Phase 1.1 :**
- ✅ Test construction : créer un `Genome` par code et vérifier que les gènes attendus existent
- ✅ Test serialize : sérialiser en JSON et vérifier la présence des gènes (deserialize en Phase 1.2)
- ✅ Test validation : forcer une valeur hors limite et vérifier qu'elle est clampée
- ✅ 23 tests unitaires passent (Gene, GeneBlock, Genome)

### 1.2 Parser texte / UI-ready
- [x] Parser simple permettant d'importer un génome depuis :
  - [x] JSON (via JsonParser et Genome::deserialize)
  - [x] format texte simple (key=value par ligne via Genome::deserializeText)
- [x] Messages d'erreur clairs pour valeurs manquantes ou types incorrects (retour bool)

**Tests Phase 1.2 :**
- ✅ Test parser JSON : charger exemple `examples/Laminaria.json` → correspond aux valeurs du GENOME.md
- ✅ Test parser texte : charger un texte d'exemple et vérifier valeurs (avec commentaires)
- ✅ Test erreurs : parser détecte type incorrect et renvoie false
- ✅ Test round-trip : serialize puis deserialize
- ✅ 45 tests unitaires passent (100%)

### 1.3 Mutations et blocs corrélés
- [x] Implémenter `GeneBlock::mutate` et intégration dans `Genome::mutateChild`
- [x] Exposer paramètres globaux : `mutationRate`, `mutationAmplitude`

**Tests Phase 1.3 :**
- ✅ Test mutation déterministe : avec rng fixé, mutation produit valeurs attendues (seed controllée)
- ✅ Test bloc : vérifier que la distribution des mutations respecte `block_mutability` vs `gene.mutability`
- ✅ Déjà implémenté et testé en Phase 1.1

---

## Phase 2 : Générateur de phénotype (Developer → Phenotype)

Objectif : transformer un `Genome` en `Phenotype` (nœuds, connexions, couleurs). Architecture pluggable : interface `Developer`.

### 2.1 API de phenotypage
- [x] Définir `Phenotype`, `PhenotypeNode`, `PhenotypeConnection` (conserver signatures de `GENOME.md`)
- [x] Interface `Developer` abstraite
- [x] Implémentation d'un `SimpleDeveloper` procédural (basé sur règles simples : arbre + paramétrage par gènes)

**Tests Phase 2.1 :**
- ✅ Test develop : `SimpleDeveloper::develop` produit un `Phenotype` valide (noeuds > 0, connexions cohérentes)
- ✅ Test invariants : positions des nodes finies, couleurs dans [0,1], scales positives
- ✅ 53 tests unitaires passent (100%)

### 2.2 Algorithme L-systemes / graphes simples
- [x] Implémenter un developer alternatif (par ex. L-system ou croissance par subdiv)
- [x] Supporter paramètres du génome (branching, tapering, symmetry, etc.)

**Tests Phase 2.2 :**
- ✅ Test comparaison : deux genomes identiques → phenotypes similaires (distance métrique basique)
- ✅ Test sensibilité : modifier petit gène → variation locale, pas altération totale (stabilité générationnelle)
- ✅ 64 tests unitaires passent (100%)

### 2.3 Export mesh minimal
- [x] Générer un mesh triangulaire simplifié à partir du `Phenotype` (vertices, normals, indices)
- [x] Exporter au format OBJ pour visualisation externe

**Tests Phase 2.3 :**
- ✅ Test OBJ export : le fichier OBJ est valide et peut être importé par un viewer (vérifier entêtes et compte de sommets/indices)
- ✅ 77 tests unitaires passent (100%)

---

## Phase 3 : Développement évolutif et mutations (Developer avancé)

### 3.1 Reproduction et crossover
- [x] Implémenter stratégies de crossover (uniform, bloc-wise)
- [x] Pipeline reproduction : parentA + parentB → enfant (crossover + mutateChild)

**Tests Phase 3.1 :**
- ✅ Test crossover uniforme : avec seed fixe, vérifier composante des gènes hérités
- ✅ Test pipeline : enfant respecte contraintes min/max et différences attendues par rapport aux parents
- ✅ 90 tests unitaires passent (100%)

### 3.2 Mutations progressives & contrôle de l'amplitude
- [x] Exposer politiques de mutation (local, bloc, global)
- [x] Tests de stabilité générationnelle (mesure statistique)

**Tests Phase 3.2 :**
- ✅ Test statique : appliquer N mutations successives → mesurer variance et vérifier cohérence avec paramètres
- ✅ Test politiques : local (indépendant), bloc (coordonné), global (amplitude commune)
- ✅ Test adaptatif : amplitude décroît progressivement (decay factor)
- ✅ Test stabilité : distance génomique et mesure de variance générationnelle
- ✅ 106 tests unitaires passent (100%)

---

## Phase 4 : Rendu et interface utilisateur (Renderer, Viewer)

Objectif : UI deux panneaux (génome ↔ 3D view). Minimal : CLI + fenêtre OpenGL pour visualiser OBJ exporté.

### 4.1 Rendu minimal OpenGL
- [x] Intégrer un renderer OpenGL basique pour charger le mesh généré
- [x] Contrôles caméra (rotation, zoom, pan)

**Tests Phase 4.1 :**
- ✅ Test build UI : cible `phenolab-app` compile avec le renderer
- ✅ Test runtime minimal : charger un mesh et afficher dans fenêtre OpenGL (smoke test)
- ✅ Test GLRenderer : initialisation GLFW, compilation shaders, chargement mesh
- ✅ Test Camera : rotation orbitale, zoom, pan, reset, matrices view/projection
- ✅ Test pipeline complet : génome → phénotype → mesh → affichage 3D
- ✅ 116 tests unitaires passent (100%)

### 4.2 UI éditeur de génome
- [x] UI simple (panneau texte/JSON + bouton Générer)
- [x] Lier l'entrée au pipeline `Developer` → affichage

**Tests Phase 4.2 :**
- ✅ Test interaction : modif génome + cliquer Générer → nouveau mesh produit et rechargé dans le viewer (smoke test)
- ✅ Interface ImGui intégrée dans GLRenderer
- ✅ Éditeur de génome avec validation JSON en temps réel
- ✅ Boutons presets (Laminaria, Jellyfish)
- ✅ Sélection de developer (Simple/L-System)
- ✅ Contrôles : seed, résolution mesh, auto-régénération
- ✅ Statistiques en temps réel (nodes, vertices, triangles)
- ✅ Fenêtre d'aide et documentation intégrée

---

## Phase 5 : Exemples, tests d'intégration, packaging et CI

### 5.1 Exemples et données
- [ ] Fournir `examples/Laminaria.json`, `examples/Jellyfish.json` (conformes au GENOME.md)
- [ ] Scripts pour générer plusieurs variations et snapshots

**Tests Phase 5.1 :**
- Test exemples : charger chaque example → `Phenotype` généré et export OBJ valide

### 5.2 Tests d'intégration et metrics
- [ ] Tests d'intégration : pipeline complet genome→mesh→viewer (smoke tests automatisés)
- [ ] Métriques de stabilité : script pour mesurer similarité parents→enfants sur N échantillons

**Tests Phase 5.2 :**
- Test pipeline complet : exécution end-to-end pour 3 examples sans erreur
- Test stabilité : statistique (variance) attendue dans un intervalle configurable

### 5.3 Packaging et CI
- [ ] Finaliser CMake et targets pour release
- [ ] Documenter comment exécuter et ajouter README section "How to build"

**Tests Phase 5.3 :**
- Test packaging : génération d'une archive binaire minimale contenant l'exécutable et les examples

---

## Annexes / points d'attention
- Lire `GENOME.md` (déjà analysé) pour conserver cohérence des signatures et gènes proposés.
- Prioriser : Phase 0 → Phase 1 → Phase 2 minimal → Phase 4 renderer smoke → itérations.
- Pour chaque phase : ajouter tests unitaires minimalistes avant d'implémenter la logique (TDD léger).

---

Si tu veux, j'applique maintenant cette roadmap dans le fichier `TODO.md` (remplacement) ou je peux créer des fichiers de phase séparés (`02_TODO_PHASE1.md`, etc.).
