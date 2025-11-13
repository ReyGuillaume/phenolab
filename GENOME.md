# Réflexions sur la structure du génome

## Principes et réflexions

1. **Gènes abstraits et neutres**

   * Aucun lien biologique : tous les gènes représentent des paramètres génériques de morphologie, de couleur, de taille, de flexibilité, etc.
   * Ex. : `growth_bias`, `branching_intensity`, `length_width_ratio`.

2. **Phénotype entièrement dérivé**

   * La structure 3D est représentée comme un **graphe de nœuds et connexions**, avec position, rotation, échelle, couleur, rigidité.
   * Les concepts biologiques comme “racine” ou “tentacule” ne sont pas codés dans le génome ; ils émergent par organisation du phénotype.

3. **Cohérence générationnelle**

   * Les enfants doivent **ressembler aux parents**.
   * Les gènes sont regroupés en **blocs corrélés** représentant des zones ou propriétés globales.
   * Les mutations sont appliquées **graduellement**, avec amplitude modulée par bloc et par type de gène.

4. **Mutations différenciées**

   * Gènes structurels globaux : faible mutabilité → conservation de la forme générale.
   * Gènes de détails locaux : mutabilité plus élevée → variations fines et esthétiques.

5. **Extensible et flexible**

   * La structure permet de créer des “développeurs” (classe `Developer`) qui traduisent le génome en phénotype selon différentes règles procédurales (L-système, graphes, champs morphogénétiques, etc.).

---

## Structures C++ améliorées

```cpp
#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <random>
#include <algorithm>

// -----------------------------
// 1. Gène abstrait
// -----------------------------
struct Gene {
    float value = 0.0f;       // Valeur du gène
    float mutability = 0.05f; // Amplitude locale de mutation
    float frequency = 0.01f;  // Probabilité de mutation par génération
    float minValue = 0.0f;
    float maxValue = 1.0f;

    void mutate(std::mt19937 &rng) {
        std::normal_distribution<float> noise(0.0f, mutability);
        if (std::bernoulli_distribution(frequency)(rng)) {
            value += noise(rng);
            value = std::clamp(value, minValue, maxValue);
        }
    }
};

// -----------------------------
// 2. Bloc de gènes corrélés
// -----------------------------
struct GeneBlock {
    std::vector<Gene*> genes;   // Pointeurs vers les gènes du bloc
    float block_mutability = 0.05f; // Amplitude de mutation globale

    void mutate(std::mt19937 &rng) {
        std::normal_distribution<float> noise(0.0f, block_mutability);
        for (auto g : genes) {
            if (std::bernoulli_distribution(g->frequency)(rng)) {
                g->value += noise(rng);
                g->value = std::clamp(g->value, g->minValue, g->maxValue);
            }
        }
    }
};

// -----------------------------
// 3. Génome complet
// -----------------------------
struct Genome {
    std::unordered_map<std::string, Gene> genes;    // Table des gènes neutres
    std::vector<GeneBlock> geneBlocks;             // Blocs corrélés pour mutations graduelles

    float mutationRate = 0.02f;                    // Facteur global
    float mutationAmplitude = 0.1f;

    // Mutation globale pour l'enfant
    void mutateChild(std::mt19937 &rng) {
        for (auto &block : geneBlocks)
            block.mutate(rng);
    }

    // Recombinaison avec un autre génome
    Genome crossover(const Genome &other, std::mt19937 &rng) const {
        Genome child = *this;
        std::bernoulli_distribution chooseOther(0.5);
        for (auto &g : child.genes) {
            if (other.genes.count(g.first) && chooseOther(rng))
                g.second.value = other.genes.at(g.first).value;
        }
        return child;
    }
};

// -----------------------------
// 4. Phénotype abstrait
// -----------------------------
struct PhenotypeNode {
    glm::vec3 position = {0,0,0};
    glm::vec3 scale    = {1,1,1};
    glm::quat rotation = {1,0,0,0};
    glm::vec3 color    = {0.5f, 0.8f, 0.5f};
    float density      = 1.0f;
    float rigidity     = 0.5f;
};

struct PhenotypeConnection {
    int from = 0;
    int to = 0;
    float weight = 1.0f;
    glm::vec3 orientationBias = {0,1,0};
};

struct Phenotype {
    std::vector<PhenotypeNode> nodes;
    std::vector<PhenotypeConnection> connections;
};

// -----------------------------
// 5. Interface développeur
// -----------------------------
class Developer {
public:
    virtual Phenotype develop(const Genome &genome, std::mt19937 &rng) const = 0;
};
```

---

### ✅ Points clés de cette version

1. **Blocs corrélés** (`GeneBlock`) → mutations graduelles et cohérentes.
2. **Séparation gènes / phénotype** → aucune spécialisation biologique.
3. **Mutation contrôlée** → conservation de la morphologie globale tout en laissant place à l’évolution.
4. **Extensible** → différents algorithmes de développement peuvent générer le phénotype à partir du génome.

## Exemples

### Génome type - algue laminaire

```cpp
Genome createLaminariaGenome() {
    Genome g;

    // --- Gènes fondamentaux ---
    g.genes["growth_bias"]          = {0.8f, 0.05f, 0.02f, 0.0f, 1.0f};
    g.genes["branching_intensity"]  = {0.1f, 0.03f, 0.02f, 0.0f, 1.0f};
    g.genes["branching_angle_mean"] = {0.2f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["curvature_bias"]       = {0.1f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["symmetry_factor"]      = {0.9f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["anisotropy_factor"]    = {0.7f, 0.05f, 0.01f, 0.0f, 1.0f};

    g.genes["base_size"]            = {0.15f, 0.02f, 0.01f, 0.05f, 0.3f};
    g.genes["length_width_ratio"]   = {5.0f, 0.2f, 0.01f, 1.0f, 10.0f};
    g.genes["tapering"]             = {0.4f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["curvature_local"]      = {0.05f, 0.02f, 0.01f, 0.0f, 0.5f};
    g.genes["roughness"]            = {0.1f, 0.03f, 0.01f, 0.0f, 0.5f};
    g.genes["connectivity_strength"] = {0.8f, 0.05f, 0.01f, 0.0f, 1.0f};

    g.genes["pigment_red"]          = {0.2f, 0.02f, 0.01f, 0.0f, 1.0f};
    g.genes["pigment_green"]        = {0.8f, 0.02f, 0.01f, 0.0f, 1.0f};
    g.genes["pigment_blue"]         = {0.2f, 0.02f, 0.01f, 0.0f, 1.0f};
    g.genes["opacity"]              = {1.0f, 0.01f, 0.01f, 0.5f, 1.0f};
    g.genes["specularity"]          = {0.1f, 0.02f, 0.01f, 0.0f, 1.0f};
    g.genes["texture_scale"]        = {0.3f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["luminescence_factor"]  = {0.0f, 0.01f, 0.01f, 0.0f, 1.0f};

    g.genes["elasticity"]           = {0.6f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["growth_rate"]          = {0.08f, 0.02f, 0.01f, 0.01f, 1.0f};
    g.genes["energy_efficiency"]    = {0.7f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["recovery_factor"]      = {0.5f, 0.05f, 0.01f, 0.0f, 1.0f};

    // --- Définition des blocs corrélés ---
    // Bloc 1 : forme globale (axe principal + symétrie)
    GeneBlock block1;
    block1.block_mutability = 0.02f; // mutations très douces pour conserver la forme
    block1.genes = { &g.genes["growth_bias"], &g.genes["symmetry_factor"], &g.genes["anisotropy_factor"] };
    g.geneBlocks.push_back(block1);

    // Bloc 2 : branching et ondulations
    GeneBlock block2;
    block2.block_mutability = 0.03f;
    block2.genes = { &g.genes["branching_intensity"], &g.genes["branching_angle_mean"], &g.genes["curvature_bias"] };
    g.geneBlocks.push_back(block2);

    // Bloc 3 : dimensions locales
    GeneBlock block3;
    block3.block_mutability = 0.05f;
    block3.genes = { &g.genes["base_size"], &g.genes["length_width_ratio"], &g.genes["tapering"], &g.genes["curvature_local"] };
    g.geneBlocks.push_back(block3);

    // Bloc 4 : matériaux et couleurs
    GeneBlock block4;
    block4.block_mutability = 0.08f;
    block4.genes = { &g.genes["pigment_red"], &g.genes["pigment_green"], &g.genes["pigment_blue"], &g.genes["opacity"], &g.genes["specularity"], &g.genes["texture_scale"] };
    g.geneBlocks.push_back(block4);

    // Bloc 5 : dynamique et flexibilité
    GeneBlock block5;
    block5.block_mutability = 0.05f;
    block5.genes = { &g.genes["elasticity"], &g.genes["growth_rate"], &g.genes["energy_efficiency"], &g.genes["recovery_factor"] };
    g.geneBlocks.push_back(block5);

    return g;
}
```

### Génome type - méduse commune

```cpp
Genome createJellyfishGenome() {
    Genome g;

    // --- Gènes fondamentaux ---
    g.genes["growth_bias"]          = {0.7f, 0.05f, 0.02f, 0.0f, 1.0f};  // expansion radiale et verticale
    g.genes["branching_intensity"]  = {0.4f, 0.05f, 0.02f, 0.0f, 1.0f};  // extensions souples
    g.genes["branching_angle_mean"] = {0.8f, 0.1f, 0.02f, 0.0f, 1.0f};   // branches horizontales/fluide
    g.genes["curvature_bias"]       = {0.3f, 0.05f, 0.02f, 0.0f, 1.0f};  // légère ondulation globale
    g.genes["symmetry_factor"]      = {0.95f, 0.05f, 0.01f, 0.0f, 1.0f}; // très symétrique
    g.genes["anisotropy_factor"]    = {0.4f, 0.05f, 0.01f, 0.0f, 1.0f};  // expansion plus horizontale

    g.genes["base_size"]            = {0.08f, 0.02f, 0.01f, 0.02f, 0.2f};
    g.genes["length_width_ratio"]   = {1.5f, 0.1f, 0.01f, 0.5f, 5.0f};
    g.genes["tapering"]             = {0.5f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["curvature_local"]      = {0.2f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["roughness"]            = {0.05f, 0.02f, 0.01f, 0.0f, 0.3f};
    g.genes["connectivity_strength"] = {0.6f, 0.05f, 0.01f, 0.0f, 1.0f};

    g.genes["pigment_red"]          = {0.4f, 0.02f, 0.01f, 0.0f, 1.0f};
    g.genes["pigment_green"]        = {0.6f, 0.02f, 0.01f, 0.0f, 1.0f};
    g.genes["pigment_blue"]         = {0.9f, 0.02f, 0.01f, 0.0f, 1.0f};  // bleu clair translucide
    g.genes["opacity"]              = {0.4f, 0.02f, 0.01f, 0.1f, 1.0f};  // semi-transparente
    g.genes["specularity"]          = {0.3f, 0.02f, 0.01f, 0.0f, 1.0f};
    g.genes["texture_scale"]        = {0.2f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["luminescence_factor"]  = {0.1f, 0.02f, 0.01f, 0.0f, 1.0f};

    g.genes["elasticity"]           = {0.9f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["growth_rate"]          = {0.05f, 0.02f, 0.01f, 0.01f, 1.0f};
    g.genes["energy_efficiency"]    = {0.7f, 0.05f, 0.01f, 0.0f, 1.0f};
    g.genes["recovery_factor"]      = {0.8f, 0.05f, 0.01f, 0.0f, 1.0f};

    // --- Définition des blocs corrélés ---
    // Bloc 1 : forme globale (cloche et symétrie)
    GeneBlock block1;
    block1.block_mutability = 0.02f; 
    block1.genes = { &g.genes["growth_bias"], &g.genes["symmetry_factor"], &g.genes["anisotropy_factor"] };
    g.geneBlocks.push_back(block1);

    // Bloc 2 : extensions/tentacules abstraits
    GeneBlock block2;
    block2.block_mutability = 0.03f;
    block2.genes = { &g.genes["branching_intensity"], &g.genes["branching_angle_mean"], &g.genes["curvature_bias"] };
    g.geneBlocks.push_back(block2);

    // Bloc 3 : dimensions locales
    GeneBlock block3;
    block3.block_mutability = 0.05f;
    block3.genes = { &g.genes["base_size"], &g.genes["length_width_ratio"], &g.genes["tapering"], &g.genes["curvature_local"] };
    g.geneBlocks.push_back(block3);

    // Bloc 4 : matériaux et couleurs
    GeneBlock block4;
    block4.block_mutability = 0.08f;
    block4.genes = { &g.genes["pigment_red"], &g.genes["pigment_green"], &g.genes["pigment_blue"], &g.genes["opacity"], &g.genes["specularity"], &g.genes["texture_scale"] };
    g.geneBlocks.push_back(block4);

    // Bloc 5 : dynamique et flexibilité
    GeneBlock block5;
    block5.block_mutability = 0.05f;
    block5.genes = { &g.genes["elasticity"], &g.genes["growth_rate"], &g.genes["energy_efficiency"], &g.genes["recovery_factor"] };
    g.geneBlocks.push_back(block5);

    return g;
}
```
