# PhenoLab — Roadmap de développement

Ce fichier contient la roadmap détaillée du projet PhenoLab, découpée en phases numérotées.
Chaque phase indique les tâches attendues et une spécification de tests unitaires / d'intégration à implémenter pour valider la fonctionnalité.

## Phase 1 : Configuration initiale et infastructure

### 1.1 Structure et build system
- [x] Créer l'arborescence complète du projet
  - [x] Dossiers `src/` (core, biology, developer, renderer, utils)
  - [x] Dossiers `examples/`, `assets/`, `tests/` (structure miroir)
  - [x] Dossiers `include/` si nécessaire
- [x] Ajouter un système de build minimal (CMakeLists)
  - [x] Cible `phenolab-core` (bibliothèque)
  - [x] Cible `phenolab-app` (exécutable minimal CLI/GUI)

**Tests Phase 1.1 :**
- ✅ Test compilation : le projet configure et compile en Debug sans erreurs (cible minimale : `phenolab-core`)
- ✅ Test dossier : tous les dossiers listés existent

### 1.2 Framework de tests et CI
- [x] Intégrer Google Test (ou Catch2)
- [x] Ajouter cible `tests` et exemples de tests
- [x] Pipeline CI minimal (GitHub Actions) pour compilation + tests

**Tests Phase 1.2 :**
- ✅ Test runner : exécuter `ctest` ou l'exécutable de tests avec succès (7 tests passent)
- ✅ Test CI : workflow GitHub Actions qui lance la compilation et les tests (`.github/workflows/ci.yml` créé)


## **Phase 2 – Interface en deux panneaux**

### 2.1 Initialisation de l'environnement graphique
* [x] Configurer GLFW pour fenêtre principale
  * [x] Créer contexte OpenGL 3.3+ (core profile)
  * [x] Configurer callbacks clavier/souris
  * [x] Initialiser gestion des événements (polling)
* [x] Intégrer Dear ImGui
  * [x] Initialiser ImGui avec backend GLFW + OpenGL3
  * [x] Configurer style et fonts
  * [x] Créer boucle de rendu principale (clear → ImGui → swap buffers)

**Tests Phase 2.1 :**
- ✅ Test fenêtre : application lance une fenêtre sans crash, affiche fond uni
- ✅ Test ImGui : fenêtre de debug ImGui (demo window) s'affiche correctement

### 2.2 Panel gauche - Éditeur JSON
* [x] Créer classe `EditorPanel`
  * [x] Widget `ImGui::InputTextMultiline` avec scroll
  * [x] Buffer texte redimensionnable (min 10KB)
  * [x] Syntax highlighting basique (optionnel, coloration manuelle)
* [x] Bouton "Générer" / "Parse Genome"
  * [x] Validation JSON basique avant parsing
  * [x] Affichage messages d'erreur en rouge si parsing échoue
  * [x] Callback vers système de génération phénotype
* [x] Bouton "Charger exemple" / "Reset"
  * [x] Charger template JSON valide depuis `assets/examples/`

**Tests Phase 2.2 :**
- ✅ Test édition : écrire et modifier JSON dans le panel sans perte
- ✅ Test validation : JSON invalide → message d'erreur s'affiche
- ✅ Test génération : JSON valide → callback déclenché avec succès

### 2.3 Panel droit - Viewport 3D OpenGL
* [x] Créer classe `Viewport3D`
  * [x] Widget `ImGui::BeginChild` avec flags pour capturer input souris
  * [x] Framebuffer offscreen pour rendu 3D isolé
  * [x] Texture attachée au framebuffer pour affichage dans ImGui
* [x] Gestion du redimensionnement
  * [x] Resize framebuffer quand panel change de taille
  * [x] Ajuster aspect ratio caméra dynamiquement
* [x] Clear color et grid de référence (optionnel)
  * [x] Dessiner grille au sol pour repères spatiaux

**Tests Phase 2.3 :**
- ✅ Test viewport : panel 3D affiche sans corruption visuelle
- ✅ Test resize : redimensionner fenêtre → viewport s'adapte correctement
- ✅ Test isolation : dessiner forme simple (cube/sphère) dans viewport

### 2.4 Layout et ergonomie
* [x] Layout horizontal splitté (ImGui Docking ou colonnes)
  * [x] Panel gauche 40% largeur, droit 60% (ajustable)
  * [x] Barre de séparation resizable avec curseur
* [x] Menu supérieur (optionnel)
  * [x] File → Load JSON, Save JSON, Quit
  * [x] View → Reset Layout
  * [x] Help → About, Controls
* [x] Barre de status (bas de fenêtre)
  * [x] Afficher FPS, nombre de vertices, état parsing

**Tests Phase 2.4 :**
- ✅ Test layout : redimensionner séparateur → panels s'ajustent
- ✅ Test menu : structure menu créée et testée
- ✅ Test status : infos FPS et vertices s'affichent et se mettent à jour

---

## **Phase 3 – Système génomique**

### 3.1 Structures de données du Genome V7 - fichier GENOME.md ✅
* [x] Implémenter types de base (`Vec3`, `Color`)
  * [x] Opérateurs mathématiques : addition, soustraction, produit scalaire, normalisation
  * [x] Serialization/deserialization JSON avec nlohmann::json
* [x] Implémenter structures évolutives
  * [x] `Meta` : id, generation, lineage
  * [x] `Evolution` : heritability, mutationOperators, recombination
  * [x] `GlobalGradients` : AP, DV, LR avec mutationRate/Magnitude
* [x] Implémenter structures morphologiques
  * [x] `Organizer` : position, radius, intensity, falloff, persistence
  * [x] `SpineNode` : pos, radius
  * [x] `Spine` : id, nodes[], growthRules, physicalConstraints, appearance, evoMeta
  * [x] `Attachment` : id, type, parentNode, orientation, size, constraints, appearance, evoMeta
* [x] Implémenter structures de cohérence
  * [x] `CorrelatedBlock` : membres liés avec mutationCoupling
  * [x] `MultiScale` : macro/meso/micro

**Tests Phase 3.1 :** ✅
- ✅ Test structures : instancier chaque struct, vérifier valeurs par défaut
- ✅ Test Vec3 : opérations math (addition, dot product, normalization)
- ✅ Test serialization : struct → JSON → struct préserve valeurs (23 tests)

### 3.2 Parsing JSON → Genome - fichier GENOME.md ✅
* [x] Classe `GenomeParser` avec méthode `parseFromJSON(json_string)`
  * [x] Parser meta, evolution, globalGradients
  * [x] Parser liste organizers (vector)
  * [x] Parser liste spines (nodes, rules, constraints, appearance)
  * [x] Parser liste attachments
  * [x] Parser correlatedBlocks et multiScale
* [x] Validation stricte avec messages d'erreur détaillés
  * [x] Vérifier champs obligatoires présents
  * [x] Vérifier types (nombre, string, array)
  * [x] Vérifier valeurs dans range valide (ex: prob ∈ [0,1], radius > 0)
  * [x] Retourner liste d'erreurs avec ligne/champ problématique
* [x] Gestion des valeurs par défaut
  * [x] Si champ optionnel absent, utiliser valeur par défaut
  * [x] Logger warnings pour champs manquants non-critiques

**Tests Phase 3.2 :** ✅
- ✅ Test parsing valide : JSON complet → Genome correct, tous champs peuplés
- ✅ Test parsing invalide : JSON incomplet → liste d'erreurs précises
- ✅ Test valeurs limites : radius=0, prob=1.5 → erreurs détectées
- ✅ Test par défaut : JSON minimal → valeurs par défaut appliquées (23 tests)

### 3.3 Validation de cohérence du Genome - fichier GENOME.md ✅
* [x] Classe `GenomeValidator`
  * [x] Valider cohérence spines : nodes en ordre croissant, radius positifs
  * [x] Valider attachments : parentNode existe, orientation normalisée
  * [x] Valider organizers : positions dans range raisonnable
  * [x] Valider correlatedBlocks : membres existent (spine-main, organizers[0]...)
  * [x] Vérifier contraintes physiques cohérentes (rigidity+elasticity < 1.5)
* [x] Retourner rapport de validation
  * [x] Niveau : ERROR, WARNING, INFO
  * [x] Message : description problème + suggestion de fix

**Tests Phase 3.3 :** ✅
- ✅ Test cohérence : parentNode invalide → ERROR détecté
- ✅ Test physique : rigidity=2.0 → WARNING suggérant valeur < 1.0
- ✅ Test references : correlatedBlock référence spine inexistant → ERROR (19 tests)

### 3.4 Génération et export de Genome ✅
* [x] Méthode `genomeToJSON()` pour sérialisation
  * [x] Export complet avec tous champs
  * [x] Pretty print avec indentation (paramètre indent)
* [x] Fonction `createDefaultGenome()` pour template de base
  * [x] Spine simple (3 nodes linéaires)
  * [x] 1 organizer central
  * [x] 2 attachments symétriques (fins)
* [x] Sauvegarde fichier
  * [x] `saveGenomeToFile(filename, genome)` écrit JSON sur disque
  * [x] `loadGenomeFromFile(filename)` charge depuis disque
  * [x] Gestion erreurs I/O avec messages clairs

**Tests Phase 3.4 :** ✅
- ✅ Test export : Genome → JSON → parsing → valeurs identiques
- ✅ Test default : createDefaultGenome() → JSON valide
- ✅ Test fichier : save puis load → données préservées (11 tests)

### 3.5 Système de mutation (optionnel, pour évolution)
* [ ] Classe `GenomeMutator`
  * [ ] Mutation paramétrique : perturber valeurs numériques (gaussian)
  * [ ] Mutation structurelle : dupliquer/supprimer node/attachment
  * [ ] Mutation swap : échanger deux elements
  * [ ] Respecter mutationRate et mutationMagnitude de chaque élément
* [ ] Appliquer contraintes post-mutation
  * [ ] Re-valider genome après mutation
  * [ ] Clamp valeurs dans ranges valides
  * [ ] Rejeter mutation si génère genome invalide

**Tests Phase 3.5 :**
- Test mutation paramétrique : perturber radius → valeur changée mais valide
- Test mutation structurelle : dupliquer node → spine.nodes.size() augmente
- Test validation post-mutation : mutation invalide → rejetée, genome inchangé

---

## **Phase 4 – Développement du phénotype**

### 4.1 Classe de base pour géométrie procédurale ✅
* [x] Classe `Phenotype` contenant la géométrie générée
  * [x] Vectors : vertices (Vec3), normals (Vec3), indices (uint32)
  * [x] Méthode `clear()` pour réinitialisation
  * [x] Méthode `addMesh(vertices, normals, indices)` pour fusion
* [x] Classe `Developer` abstraite avec méthode `develop(Genome) → Phenotype`
  * [x] `SimpleDeveloper` : implémentation basique cylindres + plans
* [x] Structures auxiliaires
  * [x] `SpineSegment` : représente segment entre deux nodes avec transform
  * [x] `AppendixMesh` : mesh d'un attachment avec position locale

**Tests Phase 4.1 :** ✅
- ✅ Test Phenotype : 5 tests (construction, addMesh, fusion multiple, clear, accessors)
- ✅ Test SimpleDeveloper : 8 tests (develop minimal/single/multiple, attachment, empty, etc.)
- ✅ Test structures auxiliaires : 2 tests (SpineSegment, AppendixMesh) - 15 tests total

### 4.2 Génération géométrie des Spines ✅
* [x] Fonction `generateSpineGeometry(Spine) → mesh`
  * [x] Pour chaque paire de nodes consécutifs :
    * [x] Calculer direction et distance
    * [x] Générer cylindre avec radius interpolé entre nodes
    * [x] Subdiviser cylindre selon longueur (detail adaptatif)
  * [x] Appliquer courbure via `curvatureSensitivity`
    * [x] Courbe Catmull-Rom entre nodes
    * [x] Modifier positions vertices pour suivre courbe
  * [x] Générer normales par averaging faces adjacentes
* [x] Gestion du branching (si `branchingProbability > 0`)
  * [x] À chaque node, probabilité de créer branch
  * [x] Angle de branch dans `branchingAngleRange`
  * [x] Si `radialRepetition=true`, créer N branches équiréparties (N=4)
  * [x] Récursion limitée pour éviter explosion exponentielle (MAX_BRANCH_DEPTH=3)

**Tests Phase 4.2 :** ✅
- ✅ Test spine linéaire : 3 nodes alignés → cylindre continu
- ✅ Test courbure : nodes non-alignés → mesh courbé avec subdivisions
- ✅ Test branching : prob=1.0, angle=45° → branch créé avec géométrie radiale
- ✅ Test radial : radialRepetition + N=4 → 4 branches équiréparties - 5 tests total

### 4.3 Génération géométrie des Attachments ✅
* [x] Fonction `generateAttachmentGeometry(Attachment, parentNodePos, parentRadius)`
  * [x] Type "planar" :
    * [x] Générer quad/polygone orienté selon `orientation`
    * [x] Taille selon `size[0]` (longueur) x `size[1]` (largeur)
    * [x] Position attachée au parentNode avec offset = parentRadius
    * [x] Subdiviser si size grande (PLANAR_SUBDIVISIONS=2 pour déformation physique future)
  * [x] Type "cylindrical" :
    * [x] Générer cylindre allongé dans direction `orientation`
    * [x] Diamètre = `size[0]`, longueur = `size[1]`
    * [x] Caps (bouts fermés) implémentés
  * [x] Calculer normales appropriées (face normale pour planar, radiales pour cylindre)
* [x] Attachement au parentNode
  * [x] Trouver position 3D du parentNode dans spine via `findNodeInSpine()`
  * [x] Appliquer offset radial + orientation
  * [x] Transformer mesh local → monde

**Tests Phase 4.3 :** ✅
- ✅ Test planar : attachment planar → quad subdivisé avec dimensions correctes
- ✅ Test cylindrical : attachment cylindrical → cylindre bien orienté avec caps
- ✅ Test attachement : parentNode=1 → position cohérente avec spine node 1
- ✅ Test orientation : orientation=[1,0,0] → appendice pointe vers X+
- ✅ Test parentNode invalide : skip gracefully sans crash - 5 tests total

### 4.4 Influence des Organizers ✅
* [x] Fonction `applyOrganizerInfluence(Phenotype, Genome)`
  * [x] Pour chaque vertex du phenotype :
    * [x] Calculer distance à chaque organizer
    * [x] Si distance < organizer.radius : appliquer influence
    * [x] Influence = intensity × exp(-distance² / falloff²)
    * [x] Modifier radius local (scaling radial du vertex)
    * [x] Modifier orientation locale (biais vers organizer)
  * [x] Influence multi-organizers : somme pondérée ou max
* [x] Application progressive
  * [x] Stocker influences par vertex pour debug
  * [x] Clamp influence totale pour éviter déformations extrêmes

**Implémentation :**
- `applyOrganizerInfluence()` : parcourt tous les vertices et applique influence de chaque organizer
- `calculateOrganizerInfluence()` : calcule facteur d'influence basé sur distance et falloff
- `calculateFalloff()` : fonction de décroissance (smoothstep à l'intérieur, exponentielle à l'extérieur du radius)
- Déplacement vers organizer : `displacement = influence × intensity × radius × 0.1`
- Clamping : `MAX_ORGANIZER_INFLUENCE = 2.0` limite l'influence totale cumulée
- Recalcul automatique des normales après déformation pour rendu correct

**Tests Phase 4.4 :** ✅
- ✅ Test organizer proche : vertices proches → radius augmenté (avgX > 0.0)
- ✅ Test organizer loin : vertices éloignés → pas d'influence (maxDiff < 1e-3)
- ✅ Test multi-organizers : deux organizers → influences combinées (avgX > 0, |avgX| < 1.0)
- ✅ Test clamp : influence excessive → vertex reste dans limites (maxDisplacement < 1.0) - 4 tests total

### 4.5 Application des contraintes physiques ✅
* [x] Fonction `applyPhysicalConstraints(Phenotype, Genome)`
  * [x] Pour chaque spine segment :
    * [x] Vérifier angle entre segments < maxBendAngle
    * [x] Si dépasse, ajuster position node suivant (redresser)
  * [x] Pour chaque attachment :
    * [x] Vérifier angle attachment/spine < maxBendAngle
    * [x] Ajuster orientation si nécessaire
  * [x] Calculer rigidity visuelle (épaisseur, densité mesh)
* [x] Validation post-contraintes
  * [x] Vérifier pas de self-intersection (basique)
  * [x] Logger warnings si contraintes forcent modifications importantes

**Implémentation :**
- `applyPhysicalConstraints()` : applique contraintes sur phénotype entier
- `calculateBendAngle()` : calcule angle entre 3 points consécutifs (produit scalaire normalisé)
- `correctBendAngles()` : parcourt vertices par triplets, corrige si angle > maxBendAngle via interpolation
- `applyRigidityScaling()` : scaling radial depuis centroïde (factor = 1 + rigidity × 0.2)
- `validateConstraints()` : vérifie ranges (rigidity, elasticity ∈ [0,1], rigidity+elasticity < 1.5, maxBendAngle ∈ [0,180])
- Recalcul automatique des normales après corrections de courbure
- `RIGIDITY_SCALE_FACTOR = 0.2` : contrôle l'effet visuel de la rigidité

**Tests Phase 4.5 :** ✅
- ✅ Test bend limit : angle > maxBendAngle → corrigé automatiquement (maxX < 0.6)
- ✅ Test rigidity : rigidity élevée → mesh plus dense/épais (avgRadiusHigh > avgRadiusLow, increase > 5%)
- ✅ Test validation : configuration impossible → warning loggé (rigidity>1.0, combined>1.5, angle>180) - 3 tests total

### 4.6 Application de l'apparence ✅
* [x] Fonction `applyAppearance(Phenotype, Genome)`
  * [x] Pour chaque spine/attachment :
    * [x] Stocker couleur de base (RGB)
    * [x] Appliquer colorVariation aléatoire par vertex (±variation%)
    * [x] Stocker roughness, metallic comme attributs vertex (pour shaders)
  * [x] Générer texture coordinates (UVs) si textures futures

**Implémentation :**
- Extension `Phenotype` : ajout membres `roughness_` et `metallic_` (std::vector<double>)
- Mise à jour `clear()` pour nettoyer propriétés matériaux
- `applyAppearance()` : moyenne des apparences de tous spines/attachments, application avec variation par vertex
- `applyColorVariation()` : variation procédurale par canal RGB, basée sur position vertex (seed déterministe)
- `simpleRandom()` : générateur pseudo-aléatoire hash-based utilisant position comme seed
- Formule variation : `result = clamp(baseColor + (random-0.5)*2*variation, 0, 1)` par canal
- Variation matériaux : ±5% aléatoire sur roughness et metallic
- Hash function : XOR + shifts + multiplications pour distribution uniforme [0,1]

**Tests Phase 4.6 :** ✅
- ✅ Test couleur : spine rouge {1,0,0} → vertices proches du rouge (r near 1.0, g,b near 0.0)
- ✅ Test variation : variation=0.3 → variance des couleurs plus élevée (highVar > lowVar×1.2)
- ✅ Test matériaux : roughness=0.8, metallic=0.2 → valeurs stockées correctement (|avg-expected| < 0.15)
- ✅ Test complet : genome complet → tous attributs présents (colors, normals, roughness, metallic) - 4 tests total
* [ ] Variation procédurale
  * [ ] Noise Perlin/Simplex pour variation naturelle
  * [ ] Gradient spatial pour effets dégradés
* [ ] Export attributs pour shaders
  * [ ] Vecteur de couleurs par vertex
  * [ ] Vecteur de propriétés matériau (roughness, metallic)

**Tests Phase 4.6 :**
- Test couleur : color=[1,0,0] → vertices rouges
- Test variation : colorVariation=0.2 → couleurs varient de ±20%
- Test roughness : roughness=0.5 → attribut stocké correctement
- Test export : attributs couleur/matériau présents pour chaque vertex

---

## **Phase 5 – Mesh & buffers OpenGL**

### 5.1 Classe de gestion des buffers OpenGL ✅
* [x] Classe `GLMesh` encapsulant VAO/VBO/EBO
  * [x] Constructeur prenant vertices, normals, colors, indices
  * [x] Méthode `upload()` : créer et remplir buffers OpenGL
  * [x] Méthode `bind()` / `unbind()`
  * [x] Méthode `draw()` : glDrawElements avec bon index count
  * [x] Destructeur : cleanup buffers (glDeleteBuffers)
* [x] Layout des vertex attributes
  * [x] Attribute 0 : position (vec3)
  * [x] Attribute 1 : normal (vec3)
  * [x] Attribute 2 : color (vec3)
  * [x] Attribute 3 : material (vec2 : roughness, metallic)
  * [x] Stride et offsets calculés automatiquement

**Implémentation :**
- Structure `Vertex` : layout interleaved (44 bytes) avec position, normal, color, material
- Classe `GLMesh` : encapsulation complète VAO/VBO/EBO avec RAII
- `upload()` : crée buffers si nécessaire, upload données, configure vertex attributes
- `setupVertexAttributes()` : configure les 4 attributes avec stride/offset automatiques
- Move semantics : constructeur et opérateur move implémentés (buffers non copiables)
- `cleanup()` : libère automatiquement les buffers OpenGL via destructeur
- Gestion erreurs : vérification glGetError() après opérations critiques
- Headers OpenGL natifs : utilise OpenGL/gl3.h (macOS) sans dépendance GLAD

**Tests Phase 5.1 :** ✅
- ✅ Test upload : triangle simple uploadé, VAO/VBO/EBO créés, counts corrects (3 vertices, 3 indices)
- ✅ Test draw : quad dessiné avec glDrawElements, pas d'erreur OpenGL
- ✅ Test cleanup : VAO supprimé après destruction du mesh (glIsVertexArray retourne false)
- ✅ Test move semantics : move constructor et assignment fonctionnent, source invalidée
- ✅ Test empty data : données vides → pas de buffers créés, isUploaded() = false
- ✅ Test re-upload : mise à jour mesh (1→3 vertices) fonctionne sans leak
- ✅ Test vertex attributes : 4 attributes activés avec sizes corrects (3,3,3,2) - 7 tests total

### 5.2 Conversion Phenotype → GLMesh
* [ ] Classe `MeshBuilder`
  * [ ] Méthode `buildFromPhenotype(Phenotype) → GLMesh`
  * [ ] Interleaver les données (pos, normal, color, material) en un buffer unique
  * [ ] Calculer bounding box pour culling futur
* [ ] Optimisation topologie
  * [ ] Dédupliquer vertices identiques (même pos/normal/color)
  * [ ] Réindexer indices pour minimiser cache misses
  * [ ] Fusionner meshes proches si bénéfique (optionnel)
* [ ] Validation mesh
  * [ ] Vérifier indices dans bounds
  * [ ] Vérifier normals normalisées
  * [ ] Logger stats : nb vertices, triangles, size buffers

**Tests Phase 5.2 :**
- Test conversion : Phenotype → GLMesh → counts cohérents
- Test déduplication : vertices dupliqués → supprimés, indices ajustés
- Test validation : indices invalides → erreur détectée

### 5.3 Shaders de base (Phong Lighting) ✅
* [x] Vertex Shader (`assets/shaders/basic.vert`)
  * [x] Input : position, normal, color, material
  * [x] Uniforms : MVP matrices (Model, View, Projection)
  * [x] Output : position world, normal world, color, material (vers fragment)
  * [x] Transformer position et normal en world space
* [x] Fragment Shader (`assets/shaders/basic.frag`)
  * [x] Input : position world, normal world, color, material
  * [x] Uniforms : lightPos, lightColor, cameraPos
  * [x] Calcul Phong :
    * [x] Ambient : color × ambientStrength
    * [x] Diffuse : max(dot(normal, -lightDir), 0) × lightColor × color
    * [x] Specular : pow(max(dot(normal, halfDir), 0), shininess) × lightColor (Blinn-Phong)
    * [x] Shininess calculé depuis roughness : mix(128, 4, roughness)
  * [x] Metallic : modulation specular (0.3 non-metal, 1.0 metal)
  * [x] Output : couleur finale (vec4 RGBA)
* [x] Classe `Shader` pour charger et compiler
  * [x] Méthode `loadFromFile(vert, frag)` et `loadFromSource()`
  * [x] Méthode `use()` / `unuse()`
  * [x] Setters uniforms : setInt, setFloat, setVec3, setMat3, setMat4
  * [x] Move semantics (non-copyable, movable)
  * [x] Gestion erreurs compilation avec logs détaillés

**Implémentation :**
- `basic.vert` : transforme vertices en world/clip space, normal matrix pour scaling non-uniforme
- `basic.frag` : Blinn-Phong (halfDir au lieu de reflect), roughness → shininess, metallic modifie specular
- `Shader` : compilation/linking avec erreurs détaillées, getUniformLocation avec cache, cleanup RAII

**Tests Phase 5.3 :** ✅
- ✅ Test compilation : shader simple compile sans erreur (CompilationFromSource)
- ✅ Test syntaxe invalide : erreur détectée avec log (CompilationFailureInvalidSyntax)
- ✅ Test uniforms : setMat4/setVec3/setFloat/setInt fonctionnent (UniformSetters)
- ✅ Test fichiers : load basic.vert/frag depuis assets/ (LoadFromFile)
- ✅ Test Phong uniforms : tous uniforms Phong passés sans erreur (PhongShaderUniforms)
- ✅ Test move semantics : constructeur/assignation move (MoveSemantics)
- ✅ Test rendu : triangle dessiné avec Phong lighting, pas d'erreur OpenGL (RenderWithPhongLighting) - 7 tests total

### 5.4 Instancing pour performances (optionnel)
* [ ] Détection des meshes répétitifs
  * [ ] Identifier attachments identiques (même type, size, appearance)
  * [ ] Grouper par signature (hash de géométrie)
* [ ] Instance buffer
  * [ ] VBO additionnel pour matrices Model par instance
  * [ ] Attribute divisor = 1 pour per-instance data
  * [ ] glDrawElementsInstanced au lieu de glDrawElements
* [ ] Gestion dynamique
  * [ ] Update instance buffer si génome change
  * [ ] Limite max instances pour éviter explosion mémoire

**Tests Phase 5.4 :**
- Test instancing : 100 attachments identiques → 1 mesh + 100 instances
- Test perf : mesurer FPS avec/sans instancing (doit être meilleur)
- Test update : changer genome → instance buffer mis à jour

### 5.5 Shaders avancés (optionnel)
* [ ] Normal mapping (si textures)
  * [ ] Tangent/bitangent calculation
  * [ ] Normal map sampling dans fragment shader
* [ ] Shadow mapping
  * [ ] Render pass pour depth map
  * [ ] Shadow test dans fragment shader
* [ ] Ambient Occlusion (SSAO)
  * [ ] Screen-space pass post-processing
  * [ ] Kernel sampling + noise texture
* [ ] Tone mapping et gamma correction
  * [ ] HDR framebuffer
  * [ ] Tone mapping (Reinhard, ACES)
  * [ ] Gamma correction 2.2

**Tests Phase 5.5 :**
- Test normal map : appliquer normal map → détails fins visibles
- Test shadows : objet projette ombre sur sol
- Test AO : coins sombres, surfaces exposées claires
- Test tone mapping : pas de clipping, transitions douces

---

## **Phase 6 – Camera et interaction**

### 6.1 Classe Camera orbitale ✅
* [x] Classe `OrbitCamera`
  * [x] Paramètres : target (center), distance, azimuth (yaw), elevation (pitch)
  * [x] Méthode `getViewMatrix()` : calcul lookAt depuis params
  * [x] Méthode `getProjectionMatrix(aspect, fov, near, far)`
  * [x] Contraintes : elevation ∈ [-89°, 89°], distance > 0.1
* [x] Calcul position caméra
  * [x] Coordonnées sphériques → cartésiennes
  * [x] Position = target + (cos(elev)×sin(azim), sin(elev), cos(elev)×cos(azim)) × distance
  * [x] Up vector calculé pour éviter gimbal lock (vecteur forward si elevation > 85°)
* [x] Fonctionnalités additionnelles
  * [x] rotate(deltaAzimuth, deltaElevation) : rotation interactive
  * [x] zoom(deltaDistance) : ajustement distance avec contraintes
  * [x] pan(deltaX, deltaY) : déplacement target en screen space
  * [x] reset() : retour position par défaut
  * [x] frameObject(center, radius) : cadrage automatique objet

**Implémentation :**
- `OrbitCamera.h` (178 lignes) : interface complète avec getters/setters, contrôles, contraintes
- `OrbitCamera.cpp` (133 lignes) : conversion sphérique→cartésien, matrices view/projection, pan scaling avec distance
- Constantes : MIN_DISTANCE=0.1, MAX_DISTANCE=1000, MIN_ELEVATION=-89°, MAX_ELEVATION=89°
- Defaults : distance=5, azimuth=0°, elevation=30°, FOV=45°, near=0.1, far=1000
- Azimuth normalization : [0, 360) automatique via setAzimuth
- Pan speed : 0.001 × distance (plus loin = déplacement plus rapide)
- frameObject : calcule distance optimale depuis FOV (distance = radius / tan(FOV/2) × 1.2 margin)
- Gimbal lock avoidé : up vector = forward si |elevation| > 85°, sinon world up (0,1,0)

**Tests Phase 6.1 :** ✅
- ✅ Test construction : default et paramétrisée (DefaultConstruction, ParameterizedConstruction)
- ✅ Test position : conversion sphérique→cartésien correcte (azim=0→z+5, azim=90→x+5, elev=89→y+5) (PositionCalculation)
- ✅ Test contraintes elevation : clamp [-89, 89] fonctionne (ElevationConstraints)
- ✅ Test contraintes distance : clamp [0.1, 1000] fonctionne (DistanceConstraints)
- ✅ Test view matrix : lookAt valide, camera pos → origin en view space (ViewMatrixCalculation)
- ✅ Test projection matrix : perspective correcte (ProjectionMatrixCalculation)
- ✅ Test rotation : orbite change position, distance constante (Rotation)
- ✅ Test zoom : distance ajustée, contraintes respectées (Zoom)
- ✅ Test pan : target déplacé, distance relative maintenue (Pan)
- ✅ Test reset : retour defaults (Reset)
- ✅ Test frame object : target=center, distance calculée depuis radius+FOV (FrameObject)
- ✅ Test MVP composition : matrices valides (MVPComposition)
- ✅ Test azimuth normalization : 450°→90°, -90°→270°, 720°→0° (AzimuthNormalization)
- ✅ Test gimbal lock : elevation extrême (88°, 89°) + rotation azimuth → matrices valides (GimbalLockHandling) - 15 tests total

### 6.2 Input souris pour contrôles caméra ✅
* [x] Rotation (clic gauche + drag)
  * [x] Capturer delta souris (dx, dy) pendant drag
  * [x] azimuth += dx × sensibilité
  * [x] elevation += dy × sensibilité
  * [x] Wrap azimuth dans [0, 360°]
  * [x] Clamp elevation
* [x] Zoom (scroll molette)
  * [x] Capturer scroll offset (yoffset)
  * [x] distance *= (1 - yoffset × zoomSpeed)
  * [x] Clamp distance ∈ [minDist, maxDist]
* [x] Pan (clic milieu ou shift+clic gauche)
  * [x] Calculer direction right/up de la caméra
  * [x] target += (right × dx + up × dy) × panSpeed
* [x] Gestion focus viewport
  * [x] Input actif uniquement si souris dans viewport 3D
  * [x] Curseur change selon mode (rotate, pan, zoom)

**Implémentation :**
- `InputManager.h` (201 lignes) : classe complète pour gestion input souris avec callbacks
- `InputManager.cpp` (145 lignes) : implémentation gestion états boutons, modes contrôle, focus viewport
- Énumération `MouseButton` : Left, Middle, Right (indices GLFW compatibles)
- Énumération `ControlMode` : None, Rotate, Pan, Zoom (déterminé automatiquement)
- Callbacks typés : RotateCallback(deltaAz, deltaEl), ZoomCallback(delta), PanCallback(deltaX, deltaY)
- Sensibilités configurables : rotate (0.5°/px défaut), zoom (0.1 défaut), pan (0.002 défaut)
- Mode rotate : clic gauche + drag → deltaAzimuth/deltaElevation calculés avec inversion Y naturelle
- Mode pan : clic milieu OU shift+clic gauche → deltaX/deltaY normalisés en coordonnées viewport
- Mode zoom : scroll molette → delta avec direction naturelle (up=zoom in)
- Focus viewport : input ignoré si `viewportFocused_=false`, reset automatique sur perte de focus
- Tracking position : `lastMouseX/Y_` avec flag `hasLastPosition_` pour éviter sauts au premier mouvement
- Non-copiable, movable : suivre pattern RAII pour ressources (même si aucune ici)

**Tests Phase 6.2 :** ✅ **14 tests passent**
- ✅ Test construction : valeurs par défaut, mode None, pas de focus (DefaultConstruction)
- ✅ Test viewport focus : setViewportFocused() get/set fonctionne (ViewportFocus)
- ✅ Test clic gauche : active mode Rotate, release → None (LeftClickRotateMode)
- ✅ Test clic milieu : active mode Pan, release → None (MiddleClickPanMode)
- ✅ Test shift+clic gauche : active mode Pan prioritaire (ShiftLeftClickPanMode)
- ✅ Test rotation callback : drag (100,100)→(150,80) → deltaAz=25°, deltaEl=10° (RotationCallback)
- ✅ Test zoom callback : scroll ±1/±2 → delta avec bon signe (ZoomCallback)
- ✅ Test pan callback : drag milieu (100,100)→(120,90) → deltaX=0.04, deltaY=-0.02 (PanCallback)
- ✅ Test pas de focus : input ignoré, callbacks non appelés (InputIgnoredWithoutFocus)
- ✅ Test perte focus : reset automatique mode et état boutons (LosingFocusResetsState)
- ✅ Test sensibilité custom : set 1.0/0.5/0.001 → appliqué correctement (CustomSensitivity)
- ✅ Test reset : clear état, mode None, input ignoré après (ResetClearsState)
- ✅ Test move semantics : constructeur/assignation move préservent état (MoveSemantics)
- ✅ Test intégration : mouvement circulaire souris → rotation cumulée cohérente (IntegrationWithOrbitCamera)

**Total tests : 204 (190 précédents + 14 nouveaux) - TOUS PASSENT ✅**

### 6.3 Intégration avec ImGui ✅
* [x] Désactivation input ImGui dans viewport
  * [x] Appeler ImGui::IsItemHovered() pour viewport
  * [x] Si hovered, capturer input souris pour caméra
  * [x] Sinon, laisser ImGui gérer input
* [x] Widget de contrôle caméra (panel debug)
  * [x] Sliders pour azimuth, elevation, distance
  * [x] Bouton "Reset Camera" → valeurs par défaut
  * [x] Affichage position caméra et target
* [x] Gizmos 3D (optionnel)
  * [x] Axes XYZ en bas du viewport (via grille existante)
  * [x] Grid au sol avec fade selon distance (déjà implémenté)

**Implémentation :**
- `Viewport3D.h` : ajout membres `m_camera` (OrbitCamera), `m_inputManager` (InputManager), `m_isHovered`, `m_showCameraDebug`
- `Viewport3D.cpp` : 
  - `setupInputCallbacks()` : wire InputManager callbacks (rotate/zoom/pan) → OrbitCamera methods
  - `handleInput()` : détecte hover via `ImGui::IsItemHovered()`, route événements souris GLFW vers InputManager
  - `renderCameraDebugPanel()` : panel ImGui avec sliders (azimuth, elevation, distance), boutons (Reset, Frame Scene), infos (position, target, mode), sensibilités
- Intégration dans `render()` : appelle `handleInput()` après affichage texture, puis `renderCameraDebugPanel()`
- Détection hover : `m_isHovered = ImGui::IsItemHovered()` après `ImGui::Image()`
- Gestion événements : conversion position souris ImGui → coordonnées viewport, détection boutons (Left/Middle/Right), drag, scroll
- Focus viewport : `setViewportFocused(m_isHovered)` active/désactive input selon hover
- Callbacks automatiques : rotation/zoom/pan déclenchent mises à jour caméra en temps réel
- Panel debug : sliders live (modifient caméra instantanément), bouton Reset (retour defaults), Frame Scene (cadrage automatique)
- Affichage infos : position/target caméra, mode contrôle actuel (None/Rotate/Pan/Zoom), sensibilités ajustables

**Tests Phase 6.3 :** ✅ **10 tests passent**
- ✅ Test camera et input manager : viewport contient instances après construction (HasCameraAndInputManager)
- ✅ Test valeurs par défaut caméra : azimuth=0°, elevation=30°, distance=5, target=origin (CameraDefaultValues)
- ✅ Test état initial InputManager : pas de focus, mode None (InputManagerDefaultState)
- ✅ Test manipulation directe : set azimuth/elevation/distance fonctionne (DirectCameraManipulation)
- ✅ Test callbacks InputManager : rotate/zoom/pan déclenchent mises à jour caméra (InputCallbacksTriggerCameraUpdates)
- ✅ Test toggle panel debug : show/hide fonctionne (CameraDebugPanelToggle)
- ✅ Test reset caméra : retour aux valeurs par défaut (CameraResetFunctionality)
- ✅ Test frame object : target=center, distance calculée depuis radius+FOV (CameraFrameObject)
- ✅ Test sensibilités : get/set rotate/zoom/pan sensitivities (InputManagerSensitivitySettings)
- ✅ Test workflow complet : focus → rotate → zoom → pan → frame → reset → unfocus (CompleteWorkflow)

**Total tests : 214 (204 précédents + 10 nouveaux) - TOUS PASSENT ✅**

### 6.4 Matrices Model/View/Projection ✅
* [x] Calcul et upload des matrices
  * [x] Model matrix : translation + rotation animée autour Y
  * [x] View matrix : depuis OrbitCamera.getViewMatrix()
  * [x] Projection matrix : depuis OrbitCamera.getProjectionMatrix(aspect)
  * [x] Normal matrix : transpose(inverse(mat3(model))) pour lighting
* [x] Uniforms shader
  * [x] Upload uModel, uView, uProjection, uNormalMatrix chaque frame
  * [x] Upload lighting uniforms : uLightDir, uLightColor, uViewPos, uAmbientStrength, uSpecularStrength
  * [x] Méthode updateShaderMatrices() appelée avant draw
* [x] Rendering moderne
  * [x] Test cube mesh : 24 vertices (6 faces colorées), 12 triangles
  * [x] Remplacer immediate mode (glBegin/glEnd) par shader-based rendering
  * [x] GLMesh avec Vertex structure (position, normal, color, material)
  * [x] Shader loading depuis assets/shaders/basic.vert et basic.frag

**Tests Phase 6.4 :** ✅ 10 tests
- ✅ ViewportHasValidCamera : camera existe avec defaults corrects
- ✅ ViewMatrixUpdatesWithCamera : matrices changent quand camera bouge
- ✅ ProjectionMatrixRespectsAspectRatio : aspects différents → projections différentes
- ✅ MVPCompositionIsValid : projection × view × model a déterminant non-nul
- ✅ ModelMatrixWithRotation : rotation 90° transforme correctement
- ✅ NormalMatrixCalculation : gère scaling non-uniforme
- ✅ CameraZoomAffectsProjection : zoom change view matrix
- ✅ CameraPanAffectsView : pan change target et view
- ✅ ViewportResizeUpdatesAspectRatio : resize → aspect ratios différents
- ✅ CompleteRenderingPipeline : pipeline complet MVP valide

### 6.5 Interaction avancée (picking) ✅
* [x] Ray casting depuis souris
  * [x] RayCaster class avec createRayFromScreen()
  * [x] Inverse MVP pour transformer NDC → monde (écran → clip → view → monde)
  * [x] Ray structure avec origin, direction, at(t)
* [x] Test intersection ray-mesh
  * [x] Möller-Trumbore algorithm pour ray-triangle intersection
  * [x] intersectMesh() parcourt tous triangles, retourne hit le plus proche
  * [x] RayHit structure : distance, hitPoint, normal, barycentric, triangleIndex
* [x] Highlight objet survolé
  * [x] updateHoverState() détecte survol via ray casting continu
  * [x] Shader uniforms : uHighlightColor, uHighlightStrength
  * [x] Hover : tint blanc subtil (strength=0.2)
  * [x] Selection : tint jaune fort (strength=0.4)
* [x] Sélection objet
  * [x] Clic gauche → performPicking() → sélection si hit valide
  * [x] Clic sur fond → désélection automatique
  * [x] État sélection persistent jusqu'au prochain clic
  * [x] Viewport3D tracking : m_hoveredObject, m_selectedObject

**Tests Phase 6.5 :** ✅ 10 tests
- ✅ RayFromScreenCenter : ray depuis centre écran pointe vers -Z, normalisé
- ✅ RayFromScreenCorners : coins génèrent rays avec bonnes directions (TL, BR)
- ✅ RayTriangleIntersectionHit : ray hit triangle, distance et barycentrics corrects
- ✅ RayTriangleIntersectionMiss : ray manque triangle (direction opposée)
- ✅ RayTriangleIntersectionOffside : ray offset latéralement manque triangle
- ✅ RayMeshIntersectionCube : ray hit cube front face, distance=4.5, z=0.5
- ✅ RayMeshIntersectionMiss : ray opposé ne touche pas mesh
- ✅ ViewportPickingIntegration : performPicking() détecte test cube
- ✅ SelectionStateChanges : état sélection get/set fonctionne
- ✅ ClosestIntersection : deux triangles → hit le plus proche détecté

---

## **Phase 7 – Pipeline complet de génération**

### 7.1 Bouton "Générer" et callback ✅
* [x] Bouton UI dans panel gauche
  * [x] ImGui::Button("Générer Créature") avec style vert visible
  * [x] Shortcut clavier : Ctrl+Enter pour générer
  * [x] État désactivé (BeginDisabled) si JSON vide ou en cours de génération
  * [x] Style couleurs: vert actif, gris désactivé
* [x] Callback au clic
  * [x] Récupérer texte du InputTextMultiline (buffer via getContent())
  * [x] Validation JSON basique avant callback
  * [x] Afficher spinner text-based (|/-\) pendant génération
  * [x] État m_isGenerating empêche clics multiples
  * [x] Callback lambda dans main.cpp avec captures: viewport, stats, status
* [x] Pipeline de génération (skeleton)
  * [x] Phase 1: Parse JSON → Genome (TODO: activer quand Phase 5.2 prête)
  * [x] Phase 2: Validate Genome (TODO: activer)
  * [x] Phase 3: Develop Phenotype (TODO: activer)
  * [x] Phase 4: Build GLMesh (TODO: activer)
  * [x] Phase 5: Update viewport (TODO: ajouter setGeneratedMesh())
  * [x] Exception handling avec try-catch
  * [x] Status updates: "Parsing JSON...", "Validating...", "Developing...", etc.

**Tests Phase 7.1 :** ✅ 12 tests
- ✅ CallbackTriggeredWithValidJSON : callback set, content correct
- ✅ EmptyContentValidation : empty content handled
- ✅ CallbackErrorHandling : callback peut retourner false
- ✅ ContentGetterSetter : get/set content fonctionne
- ✅ ErrorMessageHandling : setError/clearError
- ✅ LoadFromNonexistentFile : fichier inexistant → false
- ✅ LargeContentHandling : large JSON (1000 keys) géré
- ✅ MultipleCallbacks : callback replacement fonctionne
- ✅ WhitespaceOnlyContent : whitespace préservé
- ✅ SpecialCharactersInJSON : quotes, unicode, emoji
- ✅ CallbackExceptionHandling : callback configuration
- ✅ ContentPersistence : multiple sets persistent

### ✅ 7.2 Parsing et validation JSON
* ✅ Fonction `parseAndValidate(jsonString) → Result<Genome, Errors>`
  * ✅ Parser JSON avec nlohmann::json
  * ✅ Attraper exceptions parsing (syntaxe JSON invalide) 
  * ✅ Appeler GenomeParser::parseFromJSON()
  * ✅ Appeler GenomeValidator::validateGenome()
  * ✅ Retourner soit Genome valide, soit liste d'erreurs
* ✅ Affichage des erreurs
  * ✅ Panel "Erreurs" en rouge sous éditeur JSON (scrollable 100px height)
  * ✅ Liste des erreurs avec ligne/champ si possible
  * ✅ Formatting: [ERREUR] / [AVERTISSEMENT] avec suggestions
  * ✅ Background rouge sombre pour zone erreurs

**Implémentation Phase 7.2 :**
- `main.cpp`: Generation callback avec phases 1 (parse) et 2 (validate)
- ParseResult: `.isValid()`, `.errors` (vector de ParseError), `.genome` (optional)
- ValidationReport: `.isValid()`, `.issues` (vector de ParseError), counts
- EditorPanel: Error display avec `ImGui::BeginChild()` scrollable, background coloré
- Exception handling: try-catch pour `nlohmann::json::exception`
- Console logging: ✓ symbols, phase descriptions, warnings listing

**Tests Phase 7.2 (5 tests) :**
- ✅ ParseJSONToGenome: JSON valid → genome parsed with correct ID
- ✅ ValidateParsedGenome: Parsed genome → validation passes
- ✅ FullPipeline: parse → validate → develop (3 phases working)
- ✅ JSONSyntaxError: Invalid JSON → caught internally or as exception
- ✅ ParseErrorDetection: Incomplete JSON → errors vector populated

**Total: 251 tests passing** (5 new for Phase 7.2)

### ✅ 7.3 Génération du phénotype
* ✅ Fonction `generatePhenotype(Genome) → Phenotype`
  * ✅ Instancier Developer (SimpleDeveloper)
  * ✅ Appeler developer.develop(genome)
  * ✅ Logger temps de génération avec std::chrono
  * ✅ Retourner Phenotype avec stats (nb vertices, triangles)
* ✅ Gestion des erreurs de génération
  * ✅ Try-catch dans callback principal (std::exception)
  * ✅ Fallback : afficher message d'erreur via EditorPanel::setError()
  * ✅ Logger erreurs dans console avec std::cerr
* Optimisation incrémentale (optionnel - non implémenté)
  * Détection changements mineurs dans genome (diff)
  * Régénérer seulement parties modifiées
  * Réutiliser meshes inchangés

**Implémentation Phase 7.3 :**
- `main.cpp` Phase 3: SimpleDeveloper déjà implémenté depuis Phase 7.2
- Performance timing: `std::chrono::high_resolution_clock` pour mesure en millisecondes
- Console output: "✓ Phenotype généré: X vertices, Y triangles (Z ms)"
- Stats update: `vertexCount` et `triangleCount` mis à jour dans variables globales
- Status bar: "Génération réussie! (X vertices)" affiché dans parsingStatus
- Exception handling: catch blocks pour JSON et std::exception déjà en place

**Tests Phase 7.3 (5 tests) :**
- ✅ FullPipelineWithTiming: parse → validate → develop avec chrono, < 1000ms (0 ms observé)
- ✅ MultipleSpines: 2 spines → pas de crash (EXPECT_NO_THROW)
- ✅ ExceptionHandling: pipeline complet ne throw pas
- ✅ PerformanceBenchmark: 10 itérations, moyenne < 100ms (0 ms observé)
- ✅ StatsUpdating: vertexCount/triangleCount disponibles, relation cohérente

**Total: 256 tests passing** (251 précédents + 5 nouveaux pour Phase 7.3)

### 7.4 Conversion en mesh OpenGL ✅
* ✅ Fonction `uploadPhenotypeToGL(Phenotype) → GLMesh`
  * ✅ Appeler MeshBuilder::buildFromPhenotype()
  * ✅ Upload buffers vers GPU
  * ✅ Performance timing avec chrono (< 1ms pour 36 vertices)
  * ✅ Logger stats (vertices, triangles, memory, bounding box)
* ✅ Gestion mémoire
  * ✅ GLMesh automatique avec RAII (destructeur libère VAO/VBO/EBO)
  * ✅ Logger utilisation mémoire (KB pour vertices + indices)
  * ✅ Validation: indices out of bounds, non-triangular, NaN vertices

**Implémentation Phase 7.4 :**
- `main.cpp` Phase 4: MeshBuilder::buildFromPhenotype() décommenté et intégré
- Performance timing: std::chrono pour mesure conversion (< 1ms observé)
- Console output: "✓ Mesh built (X ms)" avec stats MeshBuilder
- Stats: originalVertexCount, triangleCount, memory usage, bounding box
- Validation: indices bounds, triangles count, vertex validity (NaN/Inf)
- Bounding box: min/max/center/radius calculés pour camera framing

**Tests Phase 7.4 (4 tests actifs) :**
- ✅ BoundingBoxCalculation: bbox correct pour vertices [-1,1] (radius 1.73)
- ✅ ValidationDetectsInvalidIndices: throw sur index out of bounds
- ✅ ValidationDetectsNonTriangularIndices: throw si indices non multiple de 3
- ✅ EmptyPhenotypeHandled: phenotype vide → GLMesh vide sans crash

**Tests redondants supprimés:** FullConversionWithTiming, FallbackForMissingData, LargeMeshPerformance, EndToEndIntegration → déjà couverts par MeshBuilderTest.IntegrationWithSimpleDeveloper et MeshBuilderTest.LargeMesh qui passent correctement.

**Total: 260 tests passing (100%)** - Tous les tests Phase 7.4 passent, tests redondants éliminés

### 7.5 Rafraîchissement du viewport 3D
* [x] Update de la scène
  * [x] Remplacer GLMesh actuel par nouveau
  * [x] Recalculer bounding box pour recentrer caméra
  * [x] Reset caméra si option "Auto-frame" activée
  * [x] Rafraîchir viewport ImGui (redraw)
* [x] Feedback utilisateur
  * [x] Message "Génération réussie : X vertices, Y triangles"
  * [x] Afficher temps de génération
  * [ ] Animation transition (fade in) pour nouveau mesh (optionnel)
* [ ] Historique (optionnel)
  * [ ] Sauvegarder dernier N genomes/phenotypes
  * [ ] Boutons "Précédent" / "Suivant" pour naviguer
  * [ ] Compare mode : afficher deux créatures côte à côte

**Tests Phase 7.5 :**
- ✅ Test refresh : après génération → viewport affiche nouveau mesh
- ✅ Test message : succès → message affiché avec stats
- ✅ Test auto-frame : grande créature → caméra ajustée pour tout voir

### 7.6 Workflow bout en bout
* [ ] Test intégration complet
  * [ ] Charger exemple JSON depuis fichier
  * [ ] Cliquer "Générer"
  * [ ] Vérifier phénotype affiché correspond au genome
  * [ ] Modifier JSON (changer radius d'un node)
  * [ ] Régénérer → observer changement dans viewport
* [ ] Performance end-to-end
  * [ ] Mesurer temps total : parsing + génération + upload
  * [ ] Objectif : < 2s pour genome moyen (5 spines, 10 attachments)
  * [ ] Profiling si trop lent (identifier bottleneck)

**Tests Phase 7.6 :**
- Test E2E : JSON → clic → viewport 3D, temps < 2s
- Test cohérence : radius=0.5 dans JSON → mesh correspond visuellement
- Test modification : éditer JSON → régénérer → changement visible

---

## **Phase 8 – Tests & validation**

### 8.1 Tests unitaires des composants
* [ ] Tests parsing
  * [ ] `test_genome_parsing_valid` : JSON complet → tous champs peuplés
  * [ ] `test_genome_parsing_missing_fields` : champs manquants → erreurs ou defaults
  * [ ] `test_genome_parsing_invalid_types` : types incorrects → erreurs
  * [ ] `test_genome_parsing_edge_cases` : valeurs limites (0, négatifs, très grands)
* [ ] Tests validation
  * [ ] `test_validation_coherence` : parentNode invalide, radius négatif → erreurs
  * [ ] `test_validation_references` : correlatedBlock références invalides → erreurs
  * [ ] `test_validation_physical` : contraintes incohérentes → warnings
* [ ] Tests génération géométrie
  * [ ] `test_spine_linear` : spine 3 nodes alignés → cylindre droit
  * [ ] `test_spine_curved` : nodes non-alignés → mesh courbé
  * [ ] `test_attachment_planar` : type planar → quad correct
  * [ ] `test_attachment_cylindrical` : type cylindrical → cylindre correct
  * [ ] `test_organizer_influence` : organizer proche → vertices modifiés
* [ ] Tests OpenGL
  * [ ] `test_mesh_upload` : Phenotype → GLMesh → buffers créés
  * [ ] `test_shader_compilation` : shaders compilent sans erreur
  * [ ] `test_draw_call` : draw() ne crash pas

**Tests Phase 8.1 :**
- Exécuter suite de tests unitaires : tous passent (100% success rate)
- Coverage > 80% sur code core (parsing, génération géométrie)

### 8.2 Tests d'intégration
* [ ] Test pipeline complet
  * [ ] `test_e2e_simple_organism` : JSON minimal → créature affichée
  * [ ] `test_e2e_complex_organism` : JSON complet (10 spines, 20 attachments) → généré
  * [ ] `test_e2e_invalid_json` : JSON invalide → erreur affichée, pas de crash
* [ ] Test interaction UI
  * [ ] `test_ui_editor_edit` : éditer JSON → modifications sauvegardées
  * [ ] `test_ui_generate_button` : clic bouton → génération déclenchée
  * [ ] `test_ui_camera_controls` : drag souris → caméra bouge
  * [ ] `test_ui_error_display` : erreur parsing → panel erreur s'affiche
* [ ] Test performances
  * [ ] `test_perf_small_genome` : genome 3 spines, 5 attachments, temps < 500ms
  * [ ] `test_perf_large_genome` : genome 20 spines, 100 attachments, temps < 5s
  * [ ] `test_perf_memory` : générer 10 créatures successives, pas de leak mémoire

**Tests Phase 8.2 :**
- Tests intégration : tous scénarios passent
- Tests perf : temps dans objectifs, pas de leak détecté (Valgrind/ASAN)

### 8.3 Validation visuelle
* [ ] Galerie d'exemples de référence
  * [ ] Créer 10 genomes de référence (algue, poisson, oiseau, etc.)
  * [ ] Générer et capturer screenshots
  * [ ] Comparer screenshots avec références (régression visuelle)
* [ ] Propriétés visuelles attendues
  * [ ] Spine linéaire → cylindre droit, pas de kinks
  * [ ] Attachment planar → plan sans déformation aberrante
  * [ ] Couleurs → correspondent au JSON (RGB correct)
  * [ ] Organizers → influence visible sur rayon/forme
* [ ] Tests interactifs
  * [ ] Tester manuellement rotation caméra → pas de flickering
  * [ ] Tester zoom extrême → pas de z-fighting, clipping OK
  * [ ] Tester modification JSON live → update fluide

**Tests Phase 8.3 :**
- Screenshots références matchent génération actuelle (diff pixel < 5%)
- Tests manuels : checklist propriétés visuelles validée

### 8.4 Validation cohérence physique
* [ ] Contraintes géométriques
  * [ ] Radius nodes > 0 → vérifié dans mesh (pas de radius négatif/nul)
  * [ ] Branching angles → mesurer angle réel entre branches, dans range attendu
  * [ ] MaxBendAngle → mesurer angle segments, < maxBendAngle
* [ ] Attachments
  * [ ] ParentNode existe → attachment bien positionné
  * [ ] Orientation normalisée → vecteur orientation de longueur 1
  * [ ] Size cohérente → dimensions mesh correspondent à size JSON
* [ ] Organizers
  * [ ] Influence calculée correctement → tester distances, falloff
  * [ ] Multi-organizers → influences s'additionnent sans overflow

**Tests Phase 8.4 :**
- `test_physical_radius_positive` : tous radius mesh > 0
- `test_physical_branching_angles` : angles mesurés dans branchingAngleRange
- `test_physical_max_bend` : aucun angle segment > maxBendAngle
- `test_attachment_position` : distance attachment-parentNode correcte

### 8.5 Tests de mutation et évolution (si implémenté)
* [ ] Mutation paramétrique
  * [ ] `test_mutation_radius` : muter radius → valeur change mais reste > 0
  * [ ] `test_mutation_color` : muter color → RGB changent, dans [0,1]
  * [ ] `test_mutation_constraints` : après mutation, contraintes respectées
* [ ] Mutation structurelle
  * [ ] `test_mutation_duplicate_node` : dupliquer node → spine.nodes +1
  * [ ] `test_mutation_delete_attachment` : supprimer attachment → attachments.size -1
  * [ ] `test_mutation_swap` : échanger deux elements → ordre inversé
* [ ] Validation post-mutation
  * [ ] `test_mutation_validation` : après mutation, genome reste valide
  * [ ] `test_mutation_reject_invalid` : mutation invalide → rejetée, genome inchangé
* [ ] Reproduction
  * [ ] `test_crossover` : deux genomes parents → enfant avec gènes mixés
  * [ ] `test_asexual` : cloner genome → identique sauf mutations

**Tests Phase 8.5 :**
- Tests mutation : toutes opérations préservent validité du genome
- Tests reproduction : enfants générés sont valides et viables

### 8.6 Documentation des tests
* [ ] Rapport de tests
  * [ ] Générer rapport HTML avec résultats (Google Test XML → HTML)
  * [ ] Inclure coverage report (gcov/lcov)
  * [ ] Screenshots exemples réussis/échoués
* [ ] Guide de test pour contributeurs
  * [ ] Comment lancer tests : `make test` ou `ctest`
  * [ ] Comment ajouter nouveau test
  * [ ] Conventions de nommage tests
* [ ] CI/CD validation
  * [ ] Tests automatiques sur chaque commit (GitHub Actions)
  * [ ] Bloquer merge si tests échouent
  * [ ] Badge "tests passing" dans README

**Tests Phase 8.6 :**
- Rapport de test généré et accessible
- CI pipeline fonctionne, runs tests automatiquement

---

## **Phase 9 – Optimisations et performance**

### 9.1 Profiling et identification des bottlenecks
* [ ] Outils de profiling
  * [ ] Intégrer Tracy Profiler ou Chrome Tracing
  * [ ] Instrumenter fonctions critiques : parsing, génération mesh, upload GL
  * [ ] Mesurer temps CPU par fonction
  * [ ] Mesurer allocations mémoire
* [ ] Identifier bottlenecks
  * [ ] Parser JSON : si lent, considérer parser plus rapide (simdjson)
  * [ ] Génération géométrie : si lent, paralléliser ou optimiser algo
  * [ ] Upload GL : si lent, réduire taille buffers ou utiliser persistent mapping
* [ ] Métriques de référence
  * [ ] Établir baseline : temps pour genome de référence
  * [ ] Objectif : réduire temps total de 50% après optimisations

**Tests Phase 9.1 :**
- Profiling activé : traces générées sans crash
- Bottlenecks identifiés : top 3 fonctions les plus lentes listées

### 9.2 Multithreading pour génération
* [ ] Parallélisation parsing JSON (optionnel)
  * [ ] Parser sections indépendantes en parallèle (spines, attachments, organizers)
  * [ ] Utiliser thread pool (std::async, TBB)
  * [ ] Joindre résultats après parsing
* [ ] Parallélisation génération géométrie
  * [ ] Générer spines en parallèle (chaque spine indépendant)
  * [ ] Générer attachments en parallèle
  * [ ] Synchroniser accès au Phenotype final (mutex ou thread-local puis merge)
  * [ ] Attention : organizer influence nécessite sync (ou post-process)
* [ ] Gestion du thread pool
  * [ ] Pool persistant pour éviter création/destruction répétée
  * [ ] Nombre threads = std::thread::hardware_concurrency()
  * [ ] Tasks granulaires pour bon load balancing

**Tests Phase 9.2 :**
- Test multithread : genome complexe → temps génération réduit (speedup > 1.5x)
- Test concurrence : pas de race conditions (ThreadSanitizer)
- Test résultat : génération parallèle ≡ séquentielle (déterminisme)

### 9.3 Réutilisation et instancing
* [ ] Cache de meshes
  * [ ] Hash géométrie attachment (type, size, appearance) → mesh
  * [ ] Si attachment identique déjà généré, réutiliser mesh
  * [ ] Stocker dans map : hash → GLMesh
  * [ ] Limiter taille cache (LRU eviction si > 100 entries)
* [ ] Instancing avancé
  * [ ] Grouper tous attachments identiques
  * [ ] Instance buffer avec matrices Model par instance
  * [ ] glDrawElementsInstanced pour dessiner en un seul call
  * [ ] Update instance buffer seulement si positions changent
* [ ] Batch rendering
  * [ ] Trier meshes par shader, texture, material
  * [ ] Minimiser changements de state OpenGL
  * [ ] Utiliser UBO (Uniform Buffer Objects) pour uniforms partagés

**Tests Phase 9.3 :**
- Test cache : générer 2x même créature → temps 2ème génération << 1ère
- Test instancing : 1000 attachments identiques → FPS reste > 60
- Test batch : mesurer draw calls (doit diminuer avec batching)

### 9.4 Minimisation des allocations
* [ ] Memory pools
  * [ ] Pool pour vertices/indices (pré-allouer buffers réutilisables)
  * [ ] Pool pour objets temporaires (Vec3, transformations)
  * [ ] Réinitialiser pools au lieu de delete/new
* [ ] Optimisations conteneurs
  * [ ] std::vector::reserve() avant boucles d'insertion
  * [ ] Utiliser emplace_back au lieu de push_back
  * [ ] Move semantics pour éviter copies (std::move)
* [ ] Small string optimization
  * [ ] IDs courts (< 16 chars) pour éviter heap allocation
  * [ ] String interning pour IDs répétés (pointer vers string unique)

**Tests Phase 9.4 :**
- Test allocations : profiler mémoire, compter allocs (doit diminuer)
- Test perf : mesurer temps avec/sans pools (doit être plus rapide)
- Test mémoire : générer N créatures, vérifier usage mémoire stable (pas de leak)

### 9.5 Optimisations GPU et shaders
* [ ] Simplification shaders
  * [ ] Remplacer calculs complexes par lookup tables (LUT)
  * [ ] Pré-calculer constantes sur CPU (ex: shininess)
  * [ ] Éviter branches (if/else) dans fragment shader si possible
* [ ] Uniform Buffer Objects (UBO)
  * [ ] Grouper uniforms fréquents (MVP, light) dans UBO
  * [ ] Update UBO une fois, utilisé par tous shaders
  * [ ] Réduire overhead setUniform
* [ ] Frustum culling
  * [ ] Tester bounding boxes vs frustum avant draw
  * [ ] Skip meshes hors champ
  * [ ] Utiliser octree/BVH pour accélérer tests si beaucoup d'objets
* [ ] Level of Detail (LOD)
  * [ ] Générer versions simplifiées du mesh (moins de triangles)
  * [ ] Utiliser LOD bas si objet loin de caméra
  * [ ] Transitions douces entre LODs

**Tests Phase 9.5 :**
- Test shaders : profiler GPU, temps fragment shader doit diminuer
- Test UBO : mesurer overhead uniforms (doit être moindre avec UBO)
- Test culling : caméra loin → FPS augmente (objets hors frustum pas dessinés)
- Test LOD : zoomer/dézoomer → LOD switch visible, FPS meilleur

### 9.6 Optimisations I/O et parsing
* [ ] Fast JSON parsing
  * [ ] Remplacer nlohmann::json par simdjson si bottleneck
  * [ ] Parsing en streaming pour très gros JSON (> 1MB)
* [ ] Compression
  * [ ] Compresser JSON sur disque (gzip)
  * [ ] Décompresser à la volée lors du load
  * [ ] Réduction taille fichiers ~70%
* [ ] Cache de phenotypes
  * [ ] Sauvegarder phenotype généré sur disque (format binaire)
  * [ ] Hash du genome → path cache
  * [ ] Si genome inchangé, charger phenotype depuis cache au lieu de régénérer
  * [ ] Invalider cache si version code change

**Tests Phase 9.6 :**
- Test fast parsing : mesurer temps parsing JSON (simdjson vs nlohmann)
- Test compression : taille fichier compressé < 50% original
- Test cache : charger depuis cache → temps << génération from scratch

### 9.7 Benchmarks et validation performance
* [ ] Suite de benchmarks
  * [ ] Benchmark parsing : divers tailles JSON (1KB, 10KB, 100KB)
  * [ ] Benchmark génération : divers complexités genome (simple, moyen, complexe)
  * [ ] Benchmark rendering : divers nombres triangles (1K, 10K, 100K, 1M)
* [ ] Objectifs de performance
  * [ ] Parsing JSON 10KB : < 10ms
  * [ ] Génération genome moyen : < 100ms
  * [ ] Rendering 100K triangles : > 60 FPS
  * [ ] Mémoire totale : < 500MB pour créature complexe
* [ ] Régression performance
  * [ ] CI run benchmarks automatiquement
  * [ ] Comparer avec baseline (commit précédent)
  * [ ] Alerter si régression > 10%

**Tests Phase 9.7 :**
- Benchmarks : tous objectifs atteints (parsing < 10ms, génération < 100ms, FPS > 60)
- CI benchmark : pipeline exécute et rapporte résultats
- Pas de régression : nouveau commit n'augmente pas temps > 10%

### 9.8 Documentation optimisations
* [ ] Guide d'optimisation
  * [ ] Documenter profiling setup (Tracy, Chrome Tracing)
  * [ ] Lister optimisations appliquées et gains mesurés
  * [ ] Conseils pour futures optimisations (where to look next)
* [ ] Performance tips pour utilisateurs
  * [ ] Recommandations taille genome (limits raisonnables)
  * [ ] Paramètres qualité vs performance (LOD, shadow quality)
  * [ ] Hardware recommandé (GPU, RAM)

**Tests Phase 9.8 :**
- Documentation écrite et accessible dans `docs/PERFORMANCE.md`
- Guide validé : contributeur peut reproduire profiling setup

---

## **Phase 10 – Fonctionnalités avancées (optionnel)**

### 10.1 Animation et simulation physique
* [ ] Système de squelette (skeleton)
  * [ ] Générer bones depuis spine nodes
  * [ ] Weights par vertex (skinning)
  * [ ] Matrices de transformation par bone
* [ ] Animation procédurale
  * [ ] Ondulation (nage, vol) basée sur sine waves
  * [ ] IK (Inverse Kinematics) pour appendices
  * [ ] Blend entre animations (idle, walk, swim)
* [ ] Simulation physique basique
  * [ ] Verlet integration pour nodes
  * [ ] Contraintes de distance (edges spine)
  * [ ] Collisions simples (sphères, plans)
* [ ] Contrôles animation
  * [ ] Timeline ImGui pour scrubbing
  * [ ] Boutons play/pause/reset
  * [ ] Sliders vitesse animation

**Tests Phase 10.1 :**
- Test skeleton : bones générés correspondent aux spine nodes
- Test animation : créature ondule de manière fluide
- Test physique : créature tombe avec gravité, rebondit sur sol

### 10.2 Système d'évolution et fitness
* [ ] Fonction de fitness
  * [ ] Critères : vitesse nage, stabilité, efficacité énergétique
  * [ ] Simulation environnement (eau, air, sol)
  * [ ] Mesurer performance créature
* [ ] Algorithme génétique
  * [ ] Population de N créatures
  * [ ] Évaluation fitness pour toutes
  * [ ] Sélection (roulette wheel, tournament)
  * [ ] Reproduction (crossover + mutation)
  * [ ] Nouvelle génération
* [ ] Visualisation évolution
  * [ ] Panel "Population" listant créatures
  * [ ] Graphe fitness au cours des générations
  * [ ] Afficher meilleure créature de chaque génération
  * [ ] Mode "gallery" montrant diversité population

**Tests Phase 10.2 :**
- Test fitness : calculer fitness pour créature test, valeur cohérente
- Test GA : run 10 générations → fitness moyenne augmente
- Test diversité : vérifier variété génotypes dans population

### 10.3 Export et partage
* [ ] Export mesh
  * [ ] Format OBJ (standard, simple)
  * [ ] Format glTF/GLB (moderne, avec matériaux)
  * [ ] Format STL (pour impression 3D)
* [ ] Export génome
  * [ ] JSON pretty-printed
  * [ ] QR code du genome (pour partage facile)
  * [ ] URL encoding pour partage web
* [ ] Import externe
  * [ ] Drag & drop fichier JSON dans application
  * [ ] Import genome depuis URL
  * [ ] Import population (batch)
* [ ] Galerie en ligne (serveur optionnel)
  * [ ] Upload créature vers serveur
  * [ ] Browse galerie communautaire
  * [ ] Like, comment, fork créatures

**Tests Phase 10.3 :**
- Test export OBJ : mesh exporté ouvre dans Blender correctement
- Test export glTF : matériaux préservés
- Test import : drag & drop JSON → créature chargée
- Test galerie : upload puis download → genome identique

### 10.4 Éditeur visuel de genome
* [ ] Éditeur graphique alternatif au JSON
  * [ ] Panel "Genome Editor" avec arbre hiérarchique
  * [ ] Spines listés avec expand/collapse
  * [ ] Nodes éditables avec sliders visuels
  * [ ] Attachments avec preview icons
* [ ] Édition directe 3D
  * [ ] Cliquer node dans viewport → sélectionner
  * [ ] Gizmos pour déplacer node (translate)
  * [ ] Gizmos pour redimensionner (scale radius)
  * [ ] Gizmos pour orienter attachments (rotate)
* [ ] Synchronisation JSON ↔ visuel
  * [ ] Modifier dans éditeur graphique → JSON mis à jour
  * [ ] Modifier JSON → éditeur graphique refresh
  * [ ] Validation temps réel des deux côtés

**Tests Phase 10.4 :**
- Test éditeur : cliquer spine → propriétés affichées
- Test gizmos : déplacer node avec gizmo → position change
- Test sync : éditer JSON → arbre graphique update
- Test validation : éditer valeur invalide → erreur immédiate

### 10.5 Mode multi-créatures et écosystème
* [ ] Scène multi-créatures
  * [ ] Charger plusieurs genomes simultanément
  * [ ] Positionner créatures dans scène 3D
  * [ ] Caméra libre pour naviguer scène
* [ ] Interactions entre créatures
  * [ ] Détection proximité (spatial hashing)
  * [ ] Comportements simples (fuite, poursuite, groupement)
  * [ ] Simulation prédateur-proie
* [ ] Environnement
  * [ ] Terrain procédural (heightmap)
  * [ ] Végétation (herbe, algues) procédurale
  * [ ] Cycles jour/nuit (lighting dynamique)
  * [ ] Particules (bulles eau, poussière)
* [ ] Interface écosystème
  * [ ] Panel "World" avec paramètres environnement
  * [ ] Panel "Creatures" listant toutes créatures actives
  * [ ] Statistiques population (nombre, fitness moyenne)

**Tests Phase 10.5 :**
- Test multi-créatures : charger 10 créatures → toutes affichées
- Test interactions : prédateur proche proie → proie fuit
- Test environnement : terrain généré sans artifacts
- Test perf : 100 créatures actives → FPS > 30

### 10.6 Outils de debug et analyse
* [ ] Visualisation debug
  * [ ] Afficher bones/skeleton en wireframe
  * [ ] Afficher normals comme flèches
  * [ ] Afficher bounding boxes
  * [ ] Afficher influence organizers (heatmap)
* [ ] Profiling in-app
  * [ ] Panel "Performance" avec graphe FPS temps réel
  * [ ] Breakdown temps : update, render, UI
  * [ ] Stats GPU : draw calls, vertices, texture memory
* [ ] Logs et diagnostics
  * [ ] Panel "Console" avec logs colorés (info, warn, error)
  * [ ] Filter logs par niveau ou mot-clé
  * [ ] Export logs vers fichier
* [ ] Outils comparaison
  * [ ] Diff entre deux genomes (highlight différences)
  * [ ] Side-by-side view de deux créatures
  * [ ] Morph animation entre deux créatures

**Tests Phase 10.6 :**
- Test debug viz : activer bones → skeleton visible
- Test profiling : panel performance affiche FPS et breakdown
- Test console : générer erreur → log apparaît en rouge
- Test diff : comparer deux genomes → différences listées

---

## **Phase 11 – Polish et release**

### 11.1 UI/UX finalisations
* [ ] Thème et style consistant
  * [ ] Choisir palette couleurs (ex: dark theme)
  * [ ] Fonts lisibles et adaptées
  * [ ] Icons pour boutons principaux
  * [ ] Transitions et animations UI subtiles
* [ ] Tooltips et aide contextuelle
  * [ ] Hover boutons → tooltip explicatif
  * [ ] Panel "Help" avec raccourcis clavier
  * [ ] Tutorial interactif pour nouveaux utilisateurs
* [ ] Gestion erreurs utilisateur
  * [ ] Messages d'erreur clairs et actionnables
  * [ ] Suggestions de fix quand erreur détectée
  * [ ] Pas de crash pour inputs invalides (graceful degradation)

**Tests Phase 11.1 :**
- Test thème : tous panels cohérents visuellement
- Test tooltips : hover tous boutons → tooltips s'affichent
- Test erreurs : inputs invalides variés → messages clairs, pas de crash

### 11.2 Documentation utilisateur
* [ ] README complet
  * [ ] Description projet
  * [ ] Screenshots / GIFs
  * [ ] Instructions build (Windows, macOS, Linux)
  * [ ] Quick start guide
* [ ] Manuel utilisateur
  * [ ] Guide interface (panels, contrôles)
  * [ ] Tutorial création première créature
  * [ ] Explication paramètres genome
  * [ ] FAQ (problèmes courants)
* [ ] Documentation développeur
  * [ ] Architecture code (diagrammes)
  * [ ] Guide contribution (CONTRIBUTING.md)
  * [ ] API reference (Doxygen ou similaire)
  * [ ] Guide extension (plugins, custom developers)

**Tests Phase 11.2 :**
- README : reviewer externe peut build et run en suivant instructions
- Manuel : tester tutorial avec utilisateur naïf → succès
- Doc dev : contributeur peut ajouter feature en suivant guide

### 11.3 Tests cross-platform
* [ ] Build Windows
  * [ ] MSVC 2019+ compilation
  * [ ] Dependencies packaging (DLLs)
  * [ ] Installer (NSIS ou Inno Setup)
* [ ] Build macOS
  * [ ] Xcode/clang compilation
  * [ ] Bundle .app avec frameworks
  * [ ] Code signing (optionnel)
* [ ] Build Linux
  * [ ] GCC/Clang compilation
  * [ ] Package .deb ou .rpm
  * [ ] AppImage pour portabilité

**Tests Phase 11.3 :**
- Test Windows : build et run sur Win10/11
- Test macOS : build et run sur macOS 12+
- Test Linux : build et run sur Ubuntu 22.04, Fedora 38

### 11.4 Release preparation
* [ ] Versioning (Semantic Versioning)
  * [ ] Définir version initiale : v0.1.0 ou v1.0.0
  * [ ] CHANGELOG.md avec historique versions
  * [ ] Git tags pour releases
* [ ] Assets finaux
  * [ ] Exemples genomes (10+ créatures variées)
  * [ ] Icône application
  * [ ] Screenshots haute qualité
  * [ ] Vidéo démo (YouTube)
* [ ] Distribution
  * [ ] GitHub Releases avec binaires
  * [ ] Itch.io page (si jeu/tool interactif)
  * [ ] Optionnel : Steam, Microsoft Store
* [ ] Communication
  * [ ] Post sur forums (Reddit, forums CG)
  * [ ] Article blog / devlog
  * [ ] Social media (Twitter, Mastodon)

**Tests Phase 11.4 :**
- Release v1.0.0 créée sur GitHub avec binaires
- Télécharger et tester binaires sur plateformes cibles
- Vidéo démo publiée et accessible

### 11.5 Feedback et itération
* [ ] Collecte feedback
  * [ ] Issue tracker GitHub actif
  * [ ] Discord/forum communauté (optionnel)
  * [ ] Analytics usage (optionnel, anonymisé)
* [ ] Bug fixes prioritaires
  * [ ] Trier issues par sévérité
  * [ ] Fix crashs critiques en priorité
  * [ ] Release patches (v1.0.1, v1.0.2...)
* [ ] Roadmap future
  * [ ] Lister features demandées par users
  * [ ] Prioriser selon impact/effort
  * [ ] Communiquer roadmap publiquement

**Tests Phase 11.5 :**
- Issues triées et labellées (bug, enhancement, priority)
- Au moins 1 patch release avec bug fixes
- Roadmap publique accessible (GitHub Projects ou ROADMAP.md)
