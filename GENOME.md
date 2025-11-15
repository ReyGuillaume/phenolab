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
