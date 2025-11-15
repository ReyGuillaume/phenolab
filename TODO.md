# PhenoLab — Roadmap de développement

Ce fichier contient la roadmap détaillée du projet PhenoLab, découpée en phases numérotées.
Chaque phase indique les tâches attendues et une spécification de tests unitaires / d'intégration à implémenter pour valider la fonctionnalité.

---

## Phase 0 : Configuration initiale et infastructure

### 0.1 Structure et build system
- [x] Créer l'arborescence complète du projet
  - [x] Dossiers `src/` (core, biology, developer, renderer, utils)
  - [x] Dossiers `examples/`, `assets/`, `tests/` (structure miroir)
  - [x] Dossiers `include/` si nécessaire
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

## Phase 1 : Génome et Modélisation

### 1.1 Définition des structures du génome
- [ ] Implémenter les structures de base du génome V7
  - [ ] Gradients globaux (AP, DV, LR)
  - [ ] Organizers avec position, rayon, intensité, falloff, persistance
  - [ ] Fields (macro, meso) avec params spécifiques (tube, lobe, noise)
  - [ ] Blocs corrélés et hiérarchie multi-échelle
- [ ] Ajouter mécanismes de mutation et héritage
  - [ ] Mutation numérique (perturbations)
  - [ ] Mutation structurelle (swap, duplication, suppression)
  - [ ] Recombinaison/crossover

**Tests Phase 1.1 :**
- [ ] Vérifier qu’un génome peut être créé, lu et modifié
- [ ] Vérifier que les mutations appliquent correctement les changements aux champs

### 1.2 Générateur de morphologie
- [ ] Créer moteur de conversion génome → modèle 3D
  - [ ] Interpréter les gradients pour positionner et dimensionner les volumes
  - [ ] Appliquer influence des organizers et champs
  - [ ] Appliquer hiérarchie multi-échelle (macro → meso)
- [ ] Implémenter surfaces et appendices simplifiés (planaires, cylindriques)
- [ ] Intégrer physique simplifiée pour rigidité et élasticité des appendices

**Tests Phase 1.2 :**
- [ ] Générer un modèle 3D simple à partir d’un génome primitif
- [ ] Vérifier que les volumes respectent les gradients et organizers
- [ ] Vérifier que la physique basique ne produit pas de collisions instables

## Phase 2 : Interface Utilisateur

### 2.1 GUI et interactions
- [ ] Créer fenêtre principale avec bibliothèque GUI (Qt, ImGui ou équivalent)
- [ ] Ajouter champ texte pour entrer/modifier le génome JSON
- [ ] Ajouter bouton “Générer” pour lancer la génération de la créature
- [ ] Ajouter boutons/menus pour sauvegarder et charger des génomes

### 2.2 Vue 3D
- [ ] Intégrer moteur de rendu 3D (OpenGL, Vulkan, ou moteur existant)
- [ ] Afficher modèle 3D généré dans la fenêtre
- [ ] Ajouter contrôles caméra (rotation, zoom, pan)
- [ ] Ajouter support de rendu des volumes planaires et cylindriques
- [ ] Optionnel : coloration selon champs de pigmentation du génome

**Tests Phase 2 :**
- [ ] Vérifier que le modèle se met à jour lors du clic sur “Générer”
- [ ] Vérifier navigation caméra et interaction fluide
- [ ] Vérifier que le champ texte lit correctement le JSON du génome

## Phase 3 : Mutations et évolution

### 3.1 Application des mutations
- [ ] Implémenter interface pour appliquer mutations aléatoires ou contrôlées
- [ ] Afficher changements en temps réel dans la vue 3D
- [ ] Implémenter historique / undo des mutations

### 3.2 Reproduction et héritage
- [ ] Permettre combinaison de deux génomes pour créer un descendant
- [ ] Appliquer crossover et persistance selon paramètres de la V7
- [ ] Ajouter indicateurs de variation morphologique

**Tests Phase 3 :**
- [ ] Vérifier que mutation et recombinaison modifient correctement le modèle
- [ ] Vérifier cohérence des blocs corrélés après mutation

## Phase 4 : Sauvegarde et export

### 4.1 Gestion des fichiers
- [ ] Implémenter sauvegarde du génome complet en JSON
- [ ] Implémenter export du modèle 3D (format OBJ/PLY simplifié)
- [ ] Ajouter interface pour charger des génomes existants

**Tests Phase 4 :**
- [ ] Vérifier que les fichiers exportés peuvent être réimportés et régénèrent le même modèle
- [ ] Vérifier l’intégrité du JSON du génome

## Phase 5 : Optimisations et extensions

### 5.1 Performance
- [ ] Optimiser génération des volumes et rendu 3D
- [ ] Implémenter culling, LOD ou simplification pour grandes créatures

### 5.2 Extensions futures
- [ ] Ajouter niveaux de détail supplémentaires si nécessaire
- [ ] Ajouter interaction physique plus réaliste (contraintes articulaires locales)
- [ ] Ajouter coloration et texture plus avancée

**Tests Phase 5 :**
- [ ] Vérifier fluidité de génération et rendu pour différents génomes
- [ ] Vérifier stabilité et absence de crash lors de mutations complexes
