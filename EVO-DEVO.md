# PhenoLab — Système Evo-Devo

## 1. Introduction

PhenoLab adopte désormais un **système Evo-Devo** pour générer des créatures biologiquement réalistes. Contrairement au modèle précédent "assemblage de segments", Evo-Devo simule le **développement embryonnaire** à partir d’un génome, en appliquant des règles morphogénétiques et des interactions cellulaires.

Ce document décrit :

* La structure de données du nouveau système.
* Les concepts clés Evo-Devo.
* Les algorithmes de développement utilisés.

---

## 2. Concepts clés

### 2.1 Génome Evo-Devo (`GenomeEvo`)

Le génome Evo-Devo contient **toutes les informations nécessaires pour générer un organisme** :

* **Morphogènes** : substances diffusant dans l’embryon, influençant la différenciation des cellules.
* **Organisateurs** : points ou régions qui émettent des morphogènes et coordonnent le développement.
* **Règles de différenciation** : logiques qui dictent comment les cellules changent de type en fonction des morphogènes.
* **Paramètres évolutifs** : taux de division, diffusion, taille des cellules, contraintes biologiques.

**Structure simplifiée :**

```cpp
struct GenomeEvo {
    std::vector<MorphogenRule> morphogens;
    std::vector<Organizer> organizers;
    std::vector<DifferentiationRule> differentiationRules;
    EvolutionParams evolutionParams;
};
```

---

### 2.2 Embryon (`Embryo`)

L’embryon est une **grille de cellules** ou une structure cellulaire dynamique qui évolue dans le temps :

* Chaque cellule est représentée par la classe `Cell` avec :

  * Type cellulaire
  * État génétique
  * Récepteurs pour morphogènes
* L’embryon applique les morphogènes et les règles du génome pour se développer étape par étape.

```cpp
struct Cell {
    CellType type;
    Vector3 position;
    std::map<MorphogenType, float> receptors;
};
```

---

### 2.3 Morphogènes

* Les morphogènes sont des substances chimiques diffusant à travers l’embryon.
* Ils influencent la **différenciation et la croissance** des cellules.
* Chaque morphogène a des propriétés :

  * Taux de diffusion
  * Dégradation
  * Concentration initiale
  * Influence sur les types cellulaires

---

### 2.4 Développeur Evo-Devo (`DeveloperEvo`)

`DeveloperEvo` est le moteur qui transforme un `GenomeEvo` en `Phenotype` :

1. Initialisation de l’embryon avec une ou plusieurs cellules initiales.
2. Boucle de développement :

   * Diffusion des morphogènes
   * Division et différenciation des cellules selon les règles
   * Application des contraintes biologiques
3. Transformation finale de la structure cellulaire en **géométrie 3D** (`Phenotype`) pour le rendu.

---

## 3. Algorithmes clés

### 3.1 Diffusion de morphogènes

* La concentration d’un morphogène `M` dans une cellule `c` à l’itération `t+1` est :

[
M_c^{t+1} = M_c^t + D \sum_{n \in voisins(c)} (M_n^t - M_c^t) - \lambda M_c^t
]

où :

* `D` = coefficient de diffusion
* `λ` = taux de dégradation
* `voisins(c)` = cellules voisines de `c`

---

### 3.2 Division et différenciation des cellules

1. Chaque cellule évalue les morphogènes présents.
2. Si les conditions de division sont remplies → la cellule se divise.
3. La nouvelle cellule peut changer de type selon une **table de différenciation** définie dans le génome.

---

### 3.3 Génération de la géométrie 3D

* Une fois le développement terminé, chaque cellule ou groupe de cellules est converti en **mesh 3D**.
* Les règles Evo-Devo permettent d’obtenir :

  * Branches
  * Appendices
  * Formes organiques naturelles
* Le résultat est stocké dans `Phenotype` pour être rendu avec OpenGL via `MeshBuilder` et `GLMesh`.

---

## 4. Pipeline global

```text
GenomeEvo (JSON)
       │
       ▼
  Embryo initial
       │
       ▼
 DeveloperEvo (diffusion, division, différenciation)
       │
       ▼
  Phenotype (vertices, couleurs, normals)
       │
       ▼
 MeshBuilder → GLMesh → Viewport3D
```

---

## 5. Avantages du système Evo-Devo

* Créatures **biologiquement cohérentes** et variées.
* Évolution plus réaliste via mutations sur morphogènes et règles de différenciation.
* Possibilité d’implémenter **interactions développementales complexes** (patterning, asymétrie, appendices dynamiques).
