# 🧪 PhenoLab

**PhenoLab** est un prototype expérimental permettant de générer des organismes 3D à partir d’un **génome abstrait**. L’objectif est de tester et valider la structure de données génomique, en visualisant immédiatement le phénotype correspondant dans un environnement interactif.

---

## Objectif

* Permettre de **saisir un génome** sous forme textuelle ou JSON.
* Générer **un organisme 3D correspondant** à ce génome.
* Observer comment le **génome influence la forme, la couleur et la structure**.
* Tester **la stabilité générationnelle et l’évolutivité** du génome.

---

## Fonctionnalités

1. **Interface en deux panneaux**

   * Saisie ou édition du génome.
   * Visualisation 3D interactive de l’organisme.

2. **Bouton “Générer”**

   * Transforme le texte du génome en un **phénotype polygonal 3D**.
   * Affiche l’organisme dans le visualiseur 3D.

3. **Visualisation en temps réel**

   * Rotation, zoom et translation de l’organisme.
   * Couleurs, échelle et forme dérivées directement du génome.

4. **Support génome abstrait**

   * Gènes neutres et modulables.
   * Mutations et blocs corrélés pour tester la stabilité morphologique.

---

## Structure du génome

Le génome est composé de **gènes abstraits** et de **blocs corrélés**.

Voir [Réflexions sur la structure du génome](./GENOME.md)

---

## Technologie

* **C++** pour la logique.
* **OpenGL** pour le rendu 3D interactif.

---

## Organisation du projet

```
PhenoLab/
│
├─ src/
│   ├─ Genome.h          # Définition des gènes et blocs corrélés
│   ├─ Phenotype.h       # Structure du phénotype 3D
│   ├─ Developer.h       # Algorithmes de développement
│   └─ Renderer.cpp      # Rendu 3D OpenGL/WebGL
│
├─ examples/
│   ├─ Laminaria.json    # Génome exemple : algue laminaire
│   └─ Jellyfish.json    # Génome exemple : méduse
│
├─ assets/               # Meshes, textures et shaders
│
└─ README.md
```

---

## Usage

1. **Lancer l’application**.
2. **Coller ou écrire un génome** dans le panneau de gauche.
3. Cliquer sur **“Générer”**.
4. Explorer l’organisme dans la vue 3D.
5. Modifier le génome pour observer **l’effet des gènes** sur le phénotype.

---

## Objectifs expérimentaux

* Valider **l’utilisabilité du génome abstrait** pour générer des organismes 3D.
* Vérifier la **stabilité morphologique** entre parents et enfants.
* Expérimenter avec **différentes règles de développement** et mutations.

---

## Pipeline

```
                          ┌───────────────────────────────────────────┐
                          │                 Interface                 │
                          │     (éditeur JSON + bouton Générer)       │
                          └───────────────────────────────────────────┘
                                            │
                                            ▼
                          ┌───────────────────────────────────────────┐
                          │       Lecture / Parsing du Génome         │
                          │    (JSON → Structures C++ internes)       │
                          └───────────────────────────────────────────┘
                                            │
                     ┌──────────────────────┼──────────────────────────────┐
                     │                      │                              │
                     ▼                      ▼                              ▼
   ┌──────────────────────────┐   ┌──────────────────────────┐   ┌──────────────────────────┐
   │  Paramètres d’Évolution  │   │     Organisateurs        │   │     Gradients Globaux    │
   │  mutation / crossover    │   │    influence morpho      │   │ AP / DV / LR             │
   └──────────────────────────┘   └──────────────────────────┘   └──────────────────────────┘
                     │                      │                              │
                     └──────────────┬───────┴──────────────┬───────────────┘
                                    ▼                      ▼
                      ┌────────────────────────────────────────────┐
                      │        Développeur (Developer.cpp)         │
                      │   Transforme le génome → phénotype brut    │
                      └────────────────────────────────────────────┘
                                    │
              ┌─────────────────────┼───────────────────────────┐
              │                     │                           │
              ▼                     ▼                           ▼
 ┌───────────────────────┐ ┌─────────────────────────┐ ┌───────────────────────────┐
 │  Spine Builder        │ │  Attachment Builder     │ │   Influence des           │
 │ - interpolation nodes │ │ - géométrie planaire    │ │   organisateurs           │
 │ - radius, curvature   │ │ - orientation / parent  │ │ - orientation / branching │
 │ - règles de croissance│ │ - contraintes locales   │ │ - modulation du radius    │
 └───────────────────────┘ └─────────────────────────┘ └───────────────────────────┘
              │                     │                           │
              └──────────────┬──────┴──────────────┬────────────┘
                             ▼                     ▼
               ┌────────────────────────────────────────────────┐
               │       Phénotype Structuré (Phenotype.h)        │
               │  - spines extrudés                             │
               │  - appendices générés                          │
               │  - contraintes physiques appliquées            │
               │  - couleurs et matériaux définis               │
               └────────────────────────────────────────────────┘
                             │
                             ▼
               ┌────────────────────────────────────────────────┐
               │       Générateur de Géométrie (Mesh Builder)   │
               │  - triangulation                               │
               │  - normals                                     │
               │  - buffers GPU (VBO / VAO / EBO)               │
               │  - optimisation mesh                           │
               └────────────────────────────────────────────────┘
                             │
                             ▼
               ┌────────────────────────────────────────────────┐
               │               Renderer OpenGL                  │
               │ - shaders (Phong/Blinn-Phong)                  │
               │ - matrices modèle/vue/projection               │
               │ - gestion lumière                              │
               │ - viewport 3D interactif                       │
               └────────────────────────────────────────────────┘
                             │
                             ▼
                  ┌───────────────────────────────────┐
                  │    Visualisation 3D Temps Réel    │
                  │ rotation · zoom · translation     │
                  │ couleur / texture / structure     │
                  └───────────────────────────────────┘

```

PhenoLab est un outil **expérimental et modulable**, pensé pour explorer la **relation entre génome abstrait et morphologie 3D**.

## Contributeurs

- Guillaume Rey
