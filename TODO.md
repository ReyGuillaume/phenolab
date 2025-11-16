# PhenoLab — Roadmap Evo-Devo

Cette roadmap décrit les étapes nécessaires pour migrer PhenoLab vers un système Evo-Devo. Chaque phase inclut des tâches et des tests unitaires ou d'intégration précis.

---

## Phase 1 : Nettoyage et préparation de l'infrastructure

### 1.1 Audit et suppression de l'ancien système
- [x] Identifier et lister tous les fichiers liés à l'ancien système (Genome, Spine, Attachment)
- [x] Supprimer ou commenter les anciens tests liés à l'ancien génome
  - [x] `test_genome.cpp`
  - [x] `test_genome_structures.cpp`
  - [x] `test_genome_parser.cpp`
  - [x] `test_genome_validator.cpp`
  - [x] `test_genome_export.cpp`
- [x] Vérifier que la compilation fonctionne après suppression
- [x] Nettoyer les références dans `main.cpp` et `EditorPanel`

**Tests Phase 1.1 :**
- ✅ Test compilation : projet compile sans erreurs après nettoyage
- ✅ Test absence de références : aucune référence à `Genome`, `Spine`, `Attachment` dans le code

### 1.2 Préparation de l'arborescence
- [x] Créer la structure de dossiers pour le système Evo-Devo :
  - [x] `src/core/evo/` pour les classes Evo-Devo
  - [x] `src/biology/` pour les concepts biologiques (Cell, Morphogen)
  - [x] `tests/evo/` pour les tests du nouveau système
- [x] Ajouter des fichiers README dans chaque nouveau dossier expliquant leur rôle
- [x] Mettre à jour `CMakeLists.txt` pour inclure les nouveaux répertoires

**Tests Phase 1.2 :**
- ✅ Test structure : tous les dossiers existent et sont dans CMake
- ✅ Test compilation : projet compile avec la nouvelle structure

### 1.3 Documentation et exemples
- [x] Créer un fichier `examples/luca_evo.json` comme premier exemple Evo-Devo complet
- [x] Documenter la structure JSON Evo-Devo dans un fichier `GENOME_EVO_SPEC.md`
  - [x] Spécification complète des champs
  - [x] Exemples annotés
  - [x] Règles de validation
- [x] Ajouter des diagrammes de classes dans `docs/architecture/`

**Tests Phase 1.3 :**
- ✅ Vérification manuelle : documentation claire et exemples lisibles

---

## Phase 2 : Refondation du core Evo-Devo

### 2.1 Nouveau modèle génomique Evo-Devo
- [x] Créer `src/core/evo/GenomeEvo.h` et `GenomeEvo.cpp`
  - [x] Structures pour morphogènes (nom, diffusion, decay, production)
  - [x] Structures pour organisateurs (type, position, morphogène, taux, rayon)
  - [x] Structures pour règles cellulaires (prolifération, différenciation, polarité)
  - [x] Structures pour paramètres mécaniques et de rendu
  - [x] Métadonnées (id, génération, parents)
- [x] Implémenter les méthodes de validation
  - [x] Vérifier cohérence des références morphogène/organisateur
  - [x] Valider les valeurs numériques (bornes, cohérence)
  - [x] Détecter les dépendances circulaires
- [x] Ajouter support sérialisation JSON (nlohmann/json)
  - [x] `toJson()` : GenomeEvo → JSON
  - [x] `fromJson()` : JSON → GenomeEvo
  - [x] Gestion des erreurs de parsing
- [x] Créer `src/core/evo/GenomeEvoParser.h` et `.cpp`
  - [x] Parser robuste avec messages d'erreur détaillés
  - [x] Validation complète du JSON avant création de GenomeEvo
  - [x] Support de valeurs par défaut pour champs optionnels

**Tests Phase 2.1 :**
- ✅ `test_genomeevo_structures.cpp` : vérifier création et accès aux structures
- ✅ `test_genomeevo_validation.cpp` : tester validation (références, valeurs, cycles)
- ✅ `test_genomeevo_serialization.cpp` : tester toJson() et fromJson()
- ✅ `test_genomeevo_parser.cpp` : parser luca.json et vérifier intégrité
- ✅ Test erreurs : JSON invalides détectés avec messages clairs

### 2.2 Développement embryonnaire : structures biologiques
- [x] Créer `src/biology/Cell.h` et `Cell.cpp`
  - [x] Type cellulaire (enum: stem, differentiated, fin_cell, etc.)
  - [x] Position 3D dans l'espace embryonnaire
  - [x] État génétique (gènes actifs/inactifs)
  - [x] Récepteurs pour morphogènes (map<string, float>)
  - [x] Méthodes : `canDivide()`, `shouldDifferentiate()`, `divide()`, `differentiate()`
  - [x] Attributs mécaniques : connections aux voisins, forces, vélocité
- [x] Créer `src/biology/Morphogen.h` et `Morphogen.cpp`
  - [x] Nom du morphogène
  - [x] Concentration locale par cellule (map<Cell*, float>)
  - [x] Paramètres : diffusion, decay, production
  - [x] Méthodes : `diffuse()`, `decay()`, `produceAt(Cell*, float)`
- [x] Créer `src/core/evo/Embryo.h` et `Embryo.cpp`
  - [x] Grille/graph de cellules (vector<Cell> ou spatial hash map)
  - [x] Liste des morphogènes actifs (map<string, Morphogen>)
  - [x] Horloge de développement (step count)
  - [x] Méthodes : `initialize()`, `step()`, `applyCellRules()`, `applyMechanics()`
  - [x] Queries spatiales : `getNeighbors()`, `getCellsInRadius()`
  - [x] État du développement : isComplete(), getCurrentStage()

**Tests Phase 2.2 :**
- [x] `test_cell.cpp` : création, division, différenciation
- [x] `test_morphogen.cpp` : diffusion, decay sur grille simple
- [x] `test_embryo_init.cpp` : initialisation depuis GenomeEvo
- [x] `test_embryo_step.cpp` : vérifier step() modifie l'état correctement
- [x] `test_spatial_queries.cpp` : getNeighbors() retourne les bonnes cellules

### 2.3 Moteur de développement : DeveloperEvo
- [x] Créer `src/core/evo/DeveloperEvo.h` et `DeveloperEvo.cpp`
  - [x] Constructeur : `DeveloperEvo(const GenomeEvo& genome)`
  - [x] Méthode principale : `Phenotype develop(int maxSteps = 100)`
  - [x] Initialisation : créer embryon initial à partir du génome
  - [x] Boucle de développement :
    1. Appliquer diffusion des morphogènes
    2. Évaluer règles de prolifération
    3. Évaluer règles de différenciation
    4. Appliquer règles de polarité
    5. Appliquer contraintes mécaniques
    6. Vérifier conditions d'arrêt
  - [x] Logs de développement : enregistrer états intermédiaires
  - [x] Gestion d'erreurs : détecter développements aberrants

**Tests Phase 2.3 :**
- [x] `test_developerevo_init.cpp` : initialisation correcte depuis GenomeEvo
- [x] `test_developerevo_simulation.cpp` : développement complet produit Phenotype valide
- [x] `test_developerevo_errors.cpp` : erreurs détectées (instabilité, trop de cellules)
- Note: Tests écrits, compilation core réussie, corrections mineures des tests en cours

### 2.4 Conversion Embryon → Phenotype
- [x] Adapter `src/core/Phenotype.h` si nécessaire
  - [x] Vérifier que la structure supporte géométrie complexe
  - [x] Ajouter métadonnées Evo-Devo (génération, parents, stats développement)
- [x] Créer `src/biology/MeshGenerator.h` et `MeshGenerator.cpp`
  - [x] `generateFromEmbryo(const Embryo& embryo, const GenomeEvo& genome) -> Phenotype`
  - [x] Algorithmes de skinning :
    - [x] Metaball/marching cubes pour enveloppe organique
    - [x] Génération de surface à partir de points cellulaires
    - [x] Subdivision adaptative selon densité cellulaire
  - [x] Gestion des types cellulaires :
    - [x] Couleur selon type (règles de rendu du génome)
    - [x] Épaisseur/texture selon différenciation
  - [x] Génération des normales et tangentes
  - [x] Optimisation du mesh (suppression vertices dupliqués, fusion triangles)
- [x] Intégrer avec `MeshBuilder` existant
  - [x] Vérifier compatibilité format Phenotype
  - [x] Tester pipeline MeshGenerator → MeshBuilder → GLMesh

**Tests Phase 2.4 :**
- [x] `test_meshgenerator_simple.cpp` : embryon minimal → Phenotype valide
- [x] `test_meshgenerator_complex.cpp` : embryon complexe → géométrie détaillée
- [x] `test_meshgenerator_colors.cpp` : types cellulaires → couleurs correctes
- [x] `test_meshgenerator_normals.cpp` : normales calculées correctement
- [x] `test_phenotype_integration.cpp` : Phenotype compatible avec MeshBuilder/GLMesh

---

---

## Phase 3 : Adaptation de l'UI et pipeline

### 3.1 Éditeur JSON Evo-Devo
- [x] Modifier `src/ui/EditorPanel.h` et `EditorPanel.cpp`
  - [x] Remplacer l'ancien éditeur par un éditeur JSON générique
  - [x] Coloration syntaxique JSON (si possible avec ImGui)
  - [x] Numérotation des lignes
  - [x] Auto-indentation
- [x] Ajouter validation en temps réel
  - [x] Parser JSON en arrière-plan pendant la saisie
  - [x] Afficher erreurs de syntaxe JSON
  - [x] Valider structure Evo-Devo et afficher warnings/erreurs
  - [x] Highlight de la ligne avec erreur
- [x] Nouveaux boutons de contrôle :
  - [x] "Charger exemple" (dropdown avec luca.json, etc.)
  - [x] "Valider génome" (validation explicite)
  - [x] "Générer embryon" (créer embryon initial)
  - [x] "Développer" (lancer simulation complète)
  - [x] "Développer étape par étape" (mode debug)
  - [x] "Exporter Phenotype" (sauver mesh en .obj)
  - [x] "Sauver génome" (export JSON modifié)
- [x] Affichage d'informations de développement
  - [x] Nombre de cellules actuelles
  - [x] Étape de développement en cours
  - [x] Temps de calcul
  - [x] Erreurs/warnings durant le développement
- [x] Panel de contrôle de simulation
  - [x] Vitesse de développement (steps/sec)
  - [x] Pause/Play/Reset
  - [x] Slider pour naviguer dans l'historique de développement

**Tests Phase 3.1 :**
- ✅ `test_editor_evo_loading.cpp` : charger luca.json dans l'éditeur (7/8 tests)
- ✅ `test_editor_evo_validation.cpp` : validation détecte erreurs JSON (7/9 tests)
- ✅ `test_editor_evo_buttons.cpp` : tous les boutons fonctionnent (12/12 tests)
- ⚠️ Test UI manuel : édition fluide, validation temps réel, messages clairs (À TESTER MANUELLEMENT)

### 3.2 Intégration viewport 3D
- [ ] Adapter `src/ui/Viewport3D.h` et `Viewport3D.cpp`
  - [ ] Recevoir Phenotype depuis DeveloperEvo
  - [ ] Supporter rendu de structures cellulaires (mode wireframe optionnel)
  - [ ] Affichage optionnel de la grille embryonnaire
  - [ ] Visualisation des morphogènes (heatmap colorée)
- [ ] Ajouter modes de visualisation :
  - [ ] Mode "Organisme" : rendu final avec skin
  - [ ] Mode "Cellules" : afficher chaque cellule comme sphère/cube
  - [ ] Mode "Morphogènes" : overlay de concentration
  - [ ] Mode "Axes" : afficher axes AP/DV/LR
- [ ] Maintenir interactions existantes
  - [ ] `OrbitCamera` : rotation, zoom, pan
  - [ ] `InputManager` : contrôles souris/clavier
  - [ ] `RayCaster` : picking de cellules individuelles
- [ ] Affichage d'informations sur picking
  - [ ] Type de cellule cliquée
  - [ ] Concentrations de morphogènes
  - [ ] Position dans l'embryon
  - [ ] Voisins et connections
- [ ] Options de rendu avancées
  - [ ] Toggle wireframe
  - [ ] Toggle normals (debug)
  - [ ] Toggle bounding box
  - [ ] Réglage de l'éclairage

**Tests Phase 3.2 :**
- ✅ `test_viewport3d_evo_render.cpp` : Phenotype Evo-Devo rendu correctement
- ✅ `test_viewport3d_modes.cpp` : tous les modes de visualisation fonctionnent
- ✅ `test_viewport3d_picking.cpp` : picking de cellules avec infos correctes
- ✅ Test UI manuel : manipulations fluides, modes visuels clairs, picking précis

### 3.3 Pipeline interactif UI
- [x] Créer classe `src/ui/SimulationController.h` et `.cpp`
  - [x] Gère le cycle : GenomeEvo → DeveloperEvo → Phenotype → Rendu
  - [x] États : Idle, Developing, Paused, Completed, Error
  - [x] Méthodes : `loadGenome()`, `startDevelopment()`, `pause()`, `resume()`, `reset()`
  - [x] Callbacks vers UI pour mise à jour
- [x] Intégrer dans `main.cpp`
  - [x] Connecter EditorPanel → SimulationController
  - [x] Connecter SimulationController → Viewport3D
  - [x] Gérer état global de l'application
- [x] Gestion d'erreurs robuste
  - [x] Attraper exceptions de parsing
  - [x] Attraper erreurs de développement
  - [x] Afficher messages utilisateur clairs
  - [x] Permettre récupération sans crash

**Tests Phase 3.3 :**
- ⏳ `test_simulation_controller.cpp` : états et transitions corrects
- ⏳ `test_pipeline_integration.cpp` : pipeline complet sans erreur
- ⏳ `test_error_recovery.cpp` : erreurs gérées gracieusement
- ⏳ Test UI manuel : workflow complet fluide et intuitif

---

---

## Phase 4 : Fonctionnalités avancées et optimisations

### 4.1 Système d'évolution
- [ ] Créer `src/core/evo/Evolution.h` et `Evolution.cpp`
  - [ ] Classe `Population` gérant un ensemble de GenomeEvo
  - [ ] Méthodes de mutation :
    - [ ] Mutation de paramètres morphogènes (diffusion, decay)
    - [ ] Mutation de positions d'organisateurs
    - [ ] Mutation de règles cellulaires (seuils, taux)
    - [ ] Mutation de paramètres mécaniques
  - [ ] Méthodes de crossover :
    - [ ] Crossover uniforme
    - [ ] Crossover par blocs fonctionnels
    - [ ] Préservation de la cohérence génomique
  - [ ] Fonction de fitness (à définir selon objectifs)
  - [ ] Sélection (tournament, roulette, elitism)
- [ ] Intégrer dans l'UI
  - [ ] Panel "Évolution"
  - [ ] Paramètres : taille population, taux mutation, taux crossover
  - [ ] Boutons : "Nouvelle génération", "Évolution automatique"
  - [ ] Affichage de statistiques (fitness moyenne, diversité)
  - [ ] Galerie d'organismes (thumbnails cliquables)

**Tests Phase 4.1 :**
- ✅ `test_mutation.cpp` : mutations produisent génomes valides
- ✅ `test_crossover.cpp` : crossover préserve cohérence
- ✅ `test_population.cpp` : population évolue correctement
- ✅ `test_evolution_ui.cpp` : UI évolution fonctionnelle

### 4.2 Optimisations de performance
- [ ] Profiler le code et identifier bottlenecks
  - [ ] Diffusion de morphogènes
  - [ ] Recherche de voisins
  - [ ] Génération de mesh
- [ ] Optimiser diffusion
  - [ ] Sparse matrix pour grandes grilles
  - [ ] Cache des voisins
  - [ ] Skip cellules inactives
- [ ] Optimiser génération de mesh
  - [ ] Parallel mesh generation (threads)
  - [ ] LOD (Level of Detail) adaptatif
  - [ ] Instancing pour cellules similaires
- [ ] Optimiser mémoire
  - [ ] Pool allocator pour cellules
  - [ ] Compression des données historiques
  - [ ] Garbage collection des cellules mortes

**Tests Phase 4.2 :**
- ✅ Benchmark : développement embryon 1000 cellules < 1s
- ✅ Benchmark : génération mesh complexe < 0.5s
- ✅ Test stabilité : simulation longue (10000 steps) sans crash ni leak

### 4.3 Export et persistance
- [ ] Implémenter export mesh
  - [ ] Format .obj (avec matériaux)
  - [ ] Format .stl (pour impression 3D)
  - [ ] Format .ply (avec couleurs)
- [ ] Implémenter export génome
  - [ ] JSON formaté (pretty-print)
  - [ ] Validation avant export
  - [ ] Métadonnées complètes
- [ ] Système de sauvegarde/chargement de session
  - [ ] Sauver état complet (génome + développement + rendu)
  - [ ] Charger et restaurer état
  - [ ] Historique de développement (replay)
- [ ] Base de données d'organismes
  - [ ] SQLite pour stocker génomes et métadonnées
  - [ ] Recherche par caractéristiques
  - [ ] Arbre généalogique

**Tests Phase 4.3 :**
- ✅ `test_export_obj.cpp` : export .obj valide et importable
- ✅ `test_export_genome.cpp` : export JSON réimportable identique
- ✅ `test_session.cpp` : sauvegarde et restauration d'état
- ✅ Test manuel : exports utilisables dans Blender/MeshLab

### 4.4 Visualisation scientifique
- [ ] Graphiques de développement
  - [ ] Courbe du nombre de cellules vs temps
  - [ ] Évolution des concentrations de morphogènes
  - [ ] Distribution spatiale des types cellulaires
- [ ] Outils d'analyse
  - [ ] Mesure de symétrie
  - [ ] Analyse de complexité morphologique
  - [ ] Détection de patterns récurrents
- [ ] Export de données pour analyse externe
  - [ ] CSV de statistiques de développement
  - [ ] Images de heatmaps
  - [ ] Vidéos de time-lapse du développement

**Tests Phase 4.4 :**
- ✅ `test_analytics.cpp` : statistiques calculées correctement
- ✅ Test UI : graphiques affichés et mis à jour
- ✅ Test export : données CSV valides et complètes

---

## Phase 5 : Tests, documentation et polish

### 5.1 Tests unitaires complets
- [ ] Atteindre >80% de couverture de code
- [ ] Tests pour tous les modules Evo-Devo
  - [ ] GenomeEvo, Cell, Morphogen, Embryo
  - [ ] DeveloperEvo, MeshGenerator
  - [ ] Evolution, Population
- [ ] Tests d'edge cases
  - [ ] Génomes minimaux/maximaux
  - [ ] Développements très courts/très longs
  - [ ] Erreurs de parsing diverses
- [ ] Tests de régression
  - [ ] Suite de génomes de référence
  - [ ] Vérifier résultats stables entre versions

**Tests Phase 5.1 :**
- ✅ Coverage report : >80% couverture
- ✅ Tous tests passent sur CI/CD
- ✅ Tests de régression : aucune régression détectée

### 5.2 Tests d'intégration
- [ ] Test pipeline complet
  - [ ] Charger luca.json → développer → rendre → exporter
- [ ] Test évolution multi-générations
  - [ ] 10 générations sans crash
  - [ ] Cohérence génomique maintenue
- [ ] Test stress
  - [ ] Embryons très grands (10000+ cellules)
  - [ ] Simulations très longues (100000+ steps)
  - [ ] Populations importantes (100+ individus)
- [ ] Test UI complète
  - [ ] Workflow utilisateur complet sans blocage
  - [ ] Tous les modes de visualisation
  - [ ] Toutes les fonctionnalités d'export

**Tests Phase 5.2 :**
- ✅ Test intégration : pipeline complet sans erreur
- ✅ Test évolution : 10 générations stables
- ✅ Test stress : simulation grande échelle stable
- ✅ Test UI : workflow complet fluide

### 5.3 Documentation
- [ ] Documenter l'API C++
  - [ ] Doxygen pour toutes les classes publiques
  - [ ] Exemples de code inline
  - [ ] Génération HTML de la doc
- [ ] Guide utilisateur
  - [ ] `docs/USER_GUIDE.md` : comment utiliser PhenoLab
  - [ ] Tutoriels pas-à-pas
  - [ ] Exemples annotés
- [ ] Guide développeur
  - [ ] `docs/DEVELOPER_GUIDE.md` : architecture, contribution
  - [ ] Diagrammes de classes et de séquence
  - [ ] Guide de contribution (coding style, tests, PR)
- [ ] Documentation scientifique
  - [ ] `docs/SCIENTIFIC_BACKGROUND.md` : concepts Evo-Devo
  - [ ] Références bibliographiques
  - [ ] Explication des algorithmes

**Tests Phase 5.3 :**
- ✅ Vérification manuelle : documentation complète et claire
- ✅ Test génération Doxygen : HTML généré sans erreur
- ✅ Review : documentation validée par beta-testeurs

### 5.4 Polish et UX
- [ ] Améliorer interface utilisateur
  - [ ] Thème sombre/clair
  - [ ] Raccourcis clavier
  - [ ] Tooltips explicatifs
  - [ ] Animations de transitions
- [ ] Messages utilisateur
  - [ ] Notifications non-intrusives
  - [ ] Confirmations pour actions destructives
  - [ ] Progression détaillée pour opérations longues
- [ ] Performance UI
  - [ ] Rendu async pour ne pas bloquer UI
  - [ ] Responsive même durant développement
- [ ] Accessibilité
  - [ ] Support clavier complet
  - [ ] Contraste suffisant
  - [ ] Tailles de police réglables

**Tests Phase 5.4 :**
- ✅ Test UX : beta-testeurs valident l'ergonomie
- ✅ Test performance UI : pas de freeze même durant calculs
- ✅ Test accessibilité : utilisation possible sans souris

### 5.5 CI/CD et release
- [ ] Configurer GitHub Actions
  - [ ] Build automatique (Linux, macOS, Windows)
  - [ ] Tests automatiques
  - [ ] Coverage reporting
  - [ ] Linting (clang-format, clang-tidy)
- [ ] Packaging
  - [ ] Binaires standalone pour chaque OS
  - [ ] Installation simplifiée
  - [ ] README avec instructions d'installation
- [ ] Release process
  - [ ] Versioning sémantique (semver)
  - [ ] Changelog automatique
  - [ ] GitHub releases avec assets
  - [ ] Documentation versionnée

**Tests Phase 5.5 :**
- ✅ CI : tous builds passent sur toutes plateformes
- ✅ Test packaging : binaires fonctionnent sur machines tierces
- ✅ Test installation : procédure simple et documentée

---

## Phase 6 : Extensions futures (optionnel)

### 6.1 Environnement et interactions
- [ ] Simuler environnement externe
  - [ ] Gravité, fluide, lumière
  - [ ] Ressources (nourriture, toxines)
- [ ] Interactions entre organismes
  - [ ] Prédation, symbiose
  - [ ] Communication chimique
- [ ] Co-évolution
  - [ ] Évolution de plusieurs espèces simultanément

### 6.2 Génétique avancée
- [ ] Réseau de régulation génétique
  - [ ] Gènes activent/inhibent d'autres gènes
  - [ ] Boucles de rétroaction
- [ ] Épigénétique
  - [ ] Modifications non génétiques héritables
  - [ ] Plasticité phénotypique

### 6.3 Export vers moteurs externes
- [ ] Export Unity (préfab avec scripts)
- [ ] Export Unreal (blueprint)
- [ ] Export Blender (add-on)
- [ ] Format GLTF/GLB pour web (Three.js)
