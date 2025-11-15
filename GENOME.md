# **Genome V7 – Système Générique et Évolutif (Détaillé)**

```json
{
  "meta": {
    "id": "ind-0001",
    "generation": 0,
    "lineage": ["root-0001"]
  },

  "evolution": {
    "heritability": {
      "parameterWeight": 0.95,
      "structuralMutationProb": 0.08,
      "crossoverProb": 0.7,
      "asexualProb": 0.1,
      "elitismRate": 0.05
    },
    "mutationOperators": {
      "numericPerturb": { "type": "gaussian", "sigmaFactor": 1.0 },
      "vectorPerturb": { "type": "gaussian", "sigmaFactor": 0.8 },
      "swapProb": 0.02,
      "duplicateProb": 0.01,
      "deleteProb": 0.01,
      "typeMutateProb": 0.02
    },
    "recombination": { "method": "twoPoint", "mixingRate": 0.5 }
  },

  "globalGradients": {
    "AP": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
    "DV": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 },
    "LR": { "value": 0.5, "mutationRate": 0.02, "mutationMagnitude": 0.05 }
  },

  "organizers": [
    {
      "id": "org-anterior",
      "position": [0,0,-0.5],
      "radius": 0.3,
      "intensity": 0.8,
      "falloff": 0.5,
      "persistence": 0.9
    },
    {
      "id": "org-posterior",
      "position": [0,0,0.5],
      "radius": 0.25,
      "intensity": 0.7,
      "falloff": 0.5,
      "persistence": 0.9
    }
  ],

  "spines": [
    {
      "id": "spine-main",
      "nodes": [
        { "pos":[0,0,-0.5], "radius":0.3 },
        { "pos":[0,0,0], "radius":0.35 },
        { "pos":[0,0,0.5], "radius":0.25 }
      ],
      "growthRules": {
        "elongationRate": 0.8,
        "radiusShrinkRate": 0.7,
        "curvatureSensitivity": 0.5,
        "neighborInfluence": 0.3,
        "branchingProbability": 0.5,
        "branchingAngleRange": [10,90],
        "radialRepetition": true
      },
      "physicalConstraints": {
        "rigidity":0.5,
        "elasticity":0.6,
        "maxBendAngle":45,
        "maxCompression":0.7,
        "breakThreshold":0.9
      },
      "appearance": {
        "color":[0.5,0.7,0.3],
        "roughness":0.2,
        "metallic":0.0,
        "colorVariation":0.15
      },
      "evoMeta": {
        "mutationRate":0.02,
        "mutationMagnitude":0.05,
        "structuralMutable": true,
        "persistence":0.9
      }
    }
  ],

  "attachments": [
    {
      "id": "limb-front-left",
      "type": "planar",
      "parentNode": 1,
      "orientation": [1,0,0],
      "size": [0.2,0.05],
      "physicalConstraints": {
        "rigidity":0.6,
        "elasticity":0.5,
        "maxBendAngle":30,
        "breakThreshold":0.85
      },
      "appearance": {
        "color":[0.6,0.4,0.3],
        "roughness":0.25,
        "metallic":0.0
      },
      "evoMeta": {
        "mutationRate":0.03,
        "mutationMagnitude":0.05,
        "structuralMutable":true,
        "persistence":0.85
      }
    }
  ],

  "correlatedBlocks": [
    {
      "id":0,
      "members":["spine-main","organizers[0]","organizers[1]","attachments[0]"],
      "mutationCoupling":0.3,
      "persistence":0.85
    }
  ],

  "multiScale": {
    "macro":["spine-main"],
    "meso":["attachments[0]"],
    "micro":[]
  }
}
```

```cpp
namespace phenolab {

using json = nlohmann::json;

// -----------------------------
// Types de base
// -----------------------------
struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

inline void to_json(json& j, Vec3 const& v) {
    j = json::array({v.x, v.y, v.z});
}
inline void from_json(json const& j, Vec3& v) {
    if (j.is_array() && j.size() >= 3) {
        v.x = j[0].get<double>();
        v.y = j[1].get<double>();
        v.z = j[2].get<double>();
    }
}

using Color = Vec3; // RGB dans [0,1]

// -----------------------------
// Meta
// -----------------------------
struct Meta {
    std::string id;
    int generation = 0;
    std::vector<std::string> lineage;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Meta, id, generation, lineage)

// -----------------------------
// Evolution
// -----------------------------
struct Heritability {
    double parameterWeight = 1.0;
    double structuralMutationProb = 0.0;
    double crossoverProb = 0.0;
    double asexualProb = 0.0;
    double elitismRate = 0.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Heritability, parameterWeight, structuralMutationProb, crossoverProb, asexualProb, elitismRate)

struct NumericPerturb {
    std::string type = "gaussian";
    double sigmaFactor = 1.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NumericPerturb, type, sigmaFactor)

struct MutationOperators {
    NumericPerturb numericPerturb;
    NumericPerturb vectorPerturb;
    double swapProb = 0.0;
    double duplicateProb = 0.0;
    double deleteProb = 0.0;
    double typeMutateProb = 0.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MutationOperators, numericPerturb, vectorPerturb, swapProb, duplicateProb, deleteProb, typeMutateProb)

struct Recombination {
    std::string method = "twoPoint";
    double mixingRate = 0.5;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Recombination, method, mixingRate)

struct Evolution {
    Heritability heritability;
    MutationOperators mutationOperators;
    Recombination recombination;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Evolution, heritability, mutationOperators, recombination)

// -----------------------------
// Gradients globaux
// -----------------------------
struct GradientParam {
    double value = 0.5;
    double mutationRate = 0.0;
    double mutationMagnitude = 0.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GradientParam, value, mutationRate, mutationMagnitude)

struct GlobalGradients {
    GradientParam AP;
    GradientParam DV;
    GradientParam LR;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GlobalGradients, AP, DV, LR)

// -----------------------------
// Organizers
// -----------------------------
struct Organizer {
    std::string id;
    Vec3 position;
    double radius = 0.1;
    double intensity = 1.0;
    double falloff = 1.0;
    double persistence = 1.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Organizer, id, position, radius, intensity, falloff, persistence)

// -----------------------------
// Spine / node / rules
// -----------------------------
struct SpineNode {
    Vec3 pos;
    double radius = 0.0;
};

inline void to_json(json& j, SpineNode const& n) {
    j = json{{"pos", n.pos}, {"radius", n.radius}};
}
inline void from_json(json const& j, SpineNode& n) {
    if (j.contains("pos")) n.pos = j.at("pos").get<Vec3>();
    if (j.contains("radius")) n.radius = j.at("radius").get<double>();
}

struct GrowthRules {
    double elongationRate = 1.0;
    double radiusShrinkRate = 1.0;
    double curvatureSensitivity = 0.0;
    double neighborInfluence = 0.0;
    double branchingProbability = 0.0;
    std::array<double,2> branchingAngleRange = {0.0, 0.0};
    bool radialRepetition = false;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GrowthRules, elongationRate, radiusShrinkRate, curvatureSensitivity, neighborInfluence, branchingProbability, branchingAngleRange, radialRepetition)

struct PhysicalConstraints {
    double rigidity = 0.5;
    double elasticity = 0.5;
    double maxBendAngle = 180.0; // degrés
    double maxCompression = 1.0;
    double breakThreshold = 1.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PhysicalConstraints, rigidity, elasticity, maxBendAngle, maxCompression, breakThreshold)

struct Appearance {
    Color color = {0.5,0.5,0.5};
    double roughness = 0.5;
    double metallic = 0.0;
    double colorVariation = 0.0; // proportionnel
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Appearance, color, roughness, metallic, colorVariation)

struct EvoMeta {
    double mutationRate = 0.01;
    double mutationMagnitude = 0.01;
    bool structuralMutable = true;
    double persistence = 1.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(EvoMeta, mutationRate, mutationMagnitude, structuralMutable, persistence)

struct Spine {
    std::string id;
    std::vector<SpineNode> nodes;
    GrowthRules growthRules;
    PhysicalConstraints physicalConstraints;
    Appearance appearance;
    EvoMeta evoMeta;
};

inline void to_json(json& j, Spine const& s) {
    j = json{
        {"id", s.id},
        {"nodes", s.nodes},
        {"growthRules", s.growthRules},
        {"physicalConstraints", s.physicalConstraints},
        {"appearance", s.appearance},
        {"evoMeta", s.evoMeta}
    };
}
inline void from_json(json const& j, Spine& s) {
    if (j.contains("id")) s.id = j.at("id").get<std::string>();
    if (j.contains("nodes")) s.nodes = j.at("nodes").get<std::vector<SpineNode>>();
    if (j.contains("growthRules")) s.growthRules = j.at("growthRules").get<GrowthRules>();
    if (j.contains("physicalConstraints")) s.physicalConstraints = j.at("physicalConstraints").get<PhysicalConstraints>();
    if (j.contains("appearance")) s.appearance = j.at("appearance").get<Appearance>();
    if (j.contains("evoMeta")) s.evoMeta = j.at("evoMeta").get<EvoMeta>();
}

// -----------------------------
// Attachments
// -----------------------------
struct Attachment {
    std::string id;
    std::string type; // "planar" | "cylindrical" | etc.
    int parentNode = -1; // index dans spine.nodes
    Vec3 orientation = {1,0,0};
    std::array<double,2> size = {0.1, 0.1};
    PhysicalConstraints physicalConstraints;
    Appearance appearance;
    EvoMeta evoMeta;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Attachment, id, type, parentNode, orientation, size, physicalConstraints, appearance, evoMeta)

// -----------------------------
// Correlated blocks
// -----------------------------
struct CorrelatedBlock {
    int id = 0;
    std::vector<std::string> members; // références textuelles: "spine-main", "organizers[0]" ...
    double mutationCoupling = 0.0;
    double persistence = 1.0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CorrelatedBlock, id, members, mutationCoupling, persistence)

// -----------------------------
// MultiScale
// -----------------------------
struct MultiScale {
    std::vector<std::string> macro;
    std::vector<std::string> meso;
    std::vector<std::string> micro;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MultiScale, macro, meso, micro)

// -----------------------------
// Genome root
// -----------------------------
struct Genome {
    Meta meta;
    Evolution evolution;
    GlobalGradients globalGradients;
    std::vector<Organizer> organizers;
    std::vector<Spine> spines;
    std::vector<Attachment> attachments;
    std::vector<CorrelatedBlock> correlatedBlocks;
    MultiScale multiScale;
};

inline void to_json(json& j, Genome const& g) {
    j = json{
        {"meta", g.meta},
        {"evolution", g.evolution},
        {"globalGradients", g.globalGradients},
        {"organizers", g.organizers},
        {"spines", g.spines},
        {"attachments", g.attachments},
        {"correlatedBlocks", g.correlatedBlocks},
        {"multiScale", g.multiScale}
    };
}
inline void from_json(json const& j, Genome& g) {
    if (j.contains("meta")) g.meta = j.at("meta").get<Meta>();
    if (j.contains("evolution")) g.evolution = j.at("evolution").get<Evolution>();
    if (j.contains("globalGradients")) g.globalGradients = j.at("globalGradients").get<GlobalGradients>();
    if (j.contains("organizers")) g.organizers = j.at("organizers").get<std::vector<Organizer>>();
    if (j.contains("spines")) g.spines = j.at("spines").get<std::vector<Spine>>();
    if (j.contains("attachments")) g.attachments = j.at("attachments").get<std::vector<Attachment>>();
    if (j.contains("correlatedBlocks")) g.correlatedBlocks = j.at("correlatedBlocks").get<std::vector<CorrelatedBlock>>();
    if (j.contains("multiScale")) g.multiScale = j.at("multiScale").get<MultiScale>();
}

} // namespace phenolab
```

---

## **Détails conceptuels**

### **1. Spines**

* Constituent le **squelette ou tronc principal**.
* Chaque **node** définit :

  * Position et rayon
  * Propriétés physiques locales (rigidité, flexibilité, seuil de casse)
  * Couleur, rugosité et variations naturelles
* **GrowthRules** contrôlent :

  * Élancement, rétrécissement, courbure
  * Probabilité et angle de branching
  * Influence locale des nodes voisins
  * Répétition radiale pour appendices multiples

### **2. Attachments**

* Appendices simples : planaires ou cylindriques.
* Chaque appendice a :

  * **ParentNode** → origine sur le spine
  * Orientation et taille
  * Contraintes physiques (limite de pli, seuil de rupture)
  * Apparence (couleur, rugosité)
* Peut évoluer via mutation ou duplication.

### **3. Organizers**

* Points d’influence globale sur la morphogenèse.
* Contrôlent rayon, orientation, branching des spines et appendices.
* Persistence permet cohérence inter-générationnelle.

### **4. PhysicalConstraints**

* Limites locales par node/appendice :

  * rigidité, élasticité
  * maxBendAngle → limite de pliabilité
  * breakThreshold → seuil de casse
* Permet **simulation réaliste de posture et mouvements**.

### **5. Appearance**

* Couleur, rugosité, métallisation, variation naturelle.
* Chaque node/appendice peut avoir sa propre apparence.

### **6. Evolution et Mutation**

* Mutation paramétrique ou structurelle :

  * Modifie node, appendices, spine, growthRules
* Duplication, suppression, swap ou type mutation
* Blocs corrélés assurent cohérence morphologique et physique

### **7. MultiScale**

* Macro → corps principal (spines)
* Meso → appendices planaires
* Micro → inutilisé pour simplification (optionnel pour détails fins)

---

## **Pourquoi ce système peut générer toutes vos formes**

1. **Volumes simples** : planaires ou cylindriques → suffisent pour algues, poissons, lapins, oiseaux.
2. **Branching et Spine nodes** : permettent corps fusiforme, membres, nageoires, feuilles.
3. **Contraintes physiques locales** : chaque appendice ou spine respecte ses limites → réalisme mécanique.
4. **Appearance** : couleur et texture locales pour diversité visuelle.
5. **Évolutivité et corrélation** : mutations locales + blocs corrélés → formes émergentes cohérentes.

---

💡 **Conclusion**

Avec ce modèle, vous pouvez :

* Simuler **évolution émergente** à partir d’un génome primitif.
* Faire apparaître **algues, méduses, poissons, lapins, oiseaux**.
* Garantir **cohérence physique et apparence**.
* Limiter la simulation à des **surfaces planes** pour performance.
