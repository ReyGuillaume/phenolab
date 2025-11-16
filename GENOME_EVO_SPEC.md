# GenomeEvo JSON Specification

**Version:** 1.0  
**Last Updated:** 2025-11-16  
**Status:** Draft

---

## Overview

This document specifies the JSON format for **GenomeEvo**, the genetic representation used in PhenoLab's Evo-Devo system. A GenomeEvo file defines a complete developmental program that transforms a single cell into a complex 3D organism through morphogen-guided embryogenesis.

### Key Concepts

- **Morphogens**: Diffusible signaling molecules that create concentration gradients
- **Organizers**: Localized sources/sinks that produce/consume morphogens
- **Cell Rules**: Behavioral rules governing proliferation, differentiation, and polarity
- **Mechanics**: Physical simulation parameters for spatial organization
- **Development**: Simulation control and stopping conditions

---

## JSON Schema

### Root Object

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| `meta` | Object | Yes | Metadata about the genome |
| `axes` | Object | Yes | Body axis definitions (AP, DV, LR) |
| `morphogens` | Object | Yes | Dictionary of morphogen definitions |
| `organizers` | Array | Yes | List of morphogen sources/sinks |
| `cellRules` | Object | Yes | Rules for cell behavior |
| `mechanics` | Object | Yes | Physical simulation parameters |
| `render` | Object | Yes | Visualization parameters |
| `development` | Object | No | Simulation control (optional) |

---

## Field Specifications

### 1. `meta` - Metadata

Identifies and describes the genome for tracking and lineage management.

```json
{
  "meta": {
    "id": "string",
    "generation": 0,
    "parents": ["parent1_id", "parent2_id"],
    "description": "Human-readable description",
    "author": "Creator name",
    "date": "YYYY-MM-DD"
  }
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `id` | String | Yes | - | Unique, alphanumeric | Unique identifier for this genome |
| `generation` | Integer | Yes | 0 | ≥ 0 | Generation number (0 = hand-designed, >0 = evolved) |
| `parents` | Array[String] | No | `[]` | Valid IDs | List of parent genome IDs |
| `description` | String | No | `""` | - | Human-readable description |
| `author` | String | No | `""` | - | Creator/designer name |
| `date` | String | No | Current date | ISO 8601 | Creation date |

**Example:**
```json
{
  "meta": {
    "id": "luca_v1",
    "generation": 0,
    "description": "LUCA - simple bilateral organism"
  }
}
```

---

### 2. `axes` - Body Axes

Defines the three principal body axes that organize spatial development.

```json
{
  "axes": {
    "AP": {
      "source": [0.0, 0.0, 0.0],
      "direction": [0.0, 1.0, 0.0]
    },
    "DV": {
      "direction": [0.0, 0.0, 1.0]
    },
    "LR": {
      "direction": [1.0, 0.0, 0.0]
    }
  }
}
```

#### AP (Anterior-Posterior) Axis

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `source` | Array[3] | No | `[0,0,0]` | 3D point | Origin point of the axis |
| `direction` | Array[3] | Yes | - | Non-zero 3D vector | Direction vector (will be normalized) |

#### DV (Dorsal-Ventral) Axis

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `direction` | Array[3] | Yes | - | Non-zero, orthogonal to AP | Direction vector |

#### LR (Left-Right) Axis

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `direction` | Array[3] | Yes | - | Non-zero, orthogonal to AP & DV | Direction vector |

**Validation Rules:**
- All direction vectors must be non-zero
- DV and LR should be orthogonal to AP (warning if not)
- Vectors will be automatically normalized to unit length

**Convention:**
- Y-up: `AP = [0,1,0]` (anterior = up)
- Z-forward: `DV = [0,0,1]` (dorsal = forward)
- X-right: `LR = [1,0,0]` (right side)

---

### 3. `morphogens` - Morphogen Definitions

Dictionary mapping morphogen names to their diffusion/decay properties.

```json
{
  "morphogens": {
    "A": {
      "diffusion": 0.8,
      "decay": 0.01,
      "production": 0.0
    }
  }
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `diffusion` | Float | Yes | - | 0.0 - 1.0 | Diffusion rate (higher = spreads faster) |
| `decay` | Float | Yes | - | 0.0 - 1.0 | Decay rate (higher = shorter lifetime) |
| `production` | Float | No | 0.0 | ≥ 0.0 | Base production rate per cell |

**Key:** Morphogen name (string, alphanumeric + underscore)

**Validation Rules:**
- At least one morphogen must be defined
- Names must be unique
- Morphogen names used in organizers and cell rules must exist

**Design Guidelines:**
- **Fast diffusion + slow decay** = long-range gradient
- **Slow diffusion + fast decay** = localized signal
- Typical values: diffusion [0.1 - 0.9], decay [0.01 - 0.1]

---

### 4. `organizers` - Morphogen Sources and Sinks

Array of localized morphogen producers or consumers.

```json
{
  "organizers": [
    {
      "type": "source",
      "morphogen": "A",
      "pos": [0.0, 0.5, 0.0],
      "rate": 1.0,
      "radius": 0.3
    }
  ]
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `type` | String | Yes | - | "source" or "sink" | Source produces, sink consumes |
| `morphogen` | String | Yes | - | Must exist in morphogens | Which morphogen to affect |
| `pos` | Array[3] | Yes | - | 3D point | Position in embryo space |
| `rate` | Float | Yes | - | > 0.0 | Production/consumption rate |
| `radius` | Float | Yes | - | > 0.0 | Spatial extent of influence |

**Validation Rules:**
- At least one organizer recommended (warning if none)
- Morphogen reference must exist
- Positions should be within reasonable bounds (e.g., [-10, 10])

**Typical Values:**
- `rate`: 0.5 - 2.0 (1.0 = standard)
- `radius`: 0.1 - 0.5 (affects spatial resolution)

---

### 5. `cellRules` - Cell Behavior Rules

Defines how cells behave during development.

```json
{
  "cellRules": {
    "proliferation": {...},
    "differentiation": [...],
    "polarity": {...}
  }
}
```

#### 5.1 `proliferation` - Cell Division Rules

```json
{
  "proliferation": {
    "morphogen": "A",
    "threshold": 0.3,
    "rate": 0.05,
    "maxDivisions": 8
  }
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `morphogen` | String | Yes | - | Must exist | Morphogen controlling division |
| `threshold` | Float | Yes | - | 0.0 - 1.0 | Minimum concentration to divide |
| `rate` | Float | Yes | - | 0.0 - 1.0 | Division probability per step |
| `maxDivisions` | Integer | No | ∞ | > 0 | Maximum divisions per cell |

**Typical Values:**
- `threshold`: 0.2 - 0.5 (higher = less proliferation)
- `rate`: 0.01 - 0.1 (higher = faster growth)

---

#### 5.2 `differentiation` - Cell Type Change Rules

Array of differentiation rules evaluated in order.

```json
{
  "differentiation": [
    {
      "target": "fin_cell",
      "morphogen": "B",
      "min": 0.5,
      "max": 1.0,
      "probability": 0.8
    },
    {
      "target": "head_cell",
      "conditions": [
        {"morphogen": "A", "min": 0.6, "max": 1.0},
        {"morphogen": "B", "min": 0.0, "max": 0.2}
      ],
      "probability": 0.9
    }
  ]
}
```

**Simple Rule (single morphogen):**

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `target` | String | Yes | - | Valid cell type | Target cell type name |
| `morphogen` | String | Yes | - | Must exist | Morphogen signal |
| `min` | Float | Yes | - | 0.0 - 1.0 | Minimum concentration |
| `max` | Float | Yes | - | 0.0 - 1.0, > min | Maximum concentration |
| `probability` | Float | No | 1.0 | 0.0 - 1.0 | Chance of differentiation |

**Complex Rule (multiple morphogens):**

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `target` | String | Yes | - | Valid cell type | Target cell type name |
| `conditions` | Array | Yes | - | At least one | List of morphogen conditions (all must be true) |
| `probability` | Float | No | 1.0 | 0.0 - 1.0 | Chance of differentiation |

**Validation Rules:**
- Rules evaluated in order (first match wins)
- Morphogen references must exist
- min < max for all conditions

**Common Cell Types:**
- `stem`: Undifferentiated (default)
- `fin_cell`: Appendage cells
- `dorsal_cell`: Back/dorsal structures
- `head_cell`: Anterior structures

---

#### 5.3 `polarity` - Oriented Growth Rules

```json
{
  "polarity": {
    "axis": "AP",
    "sensitivity": 0.8,
    "morphogenGradient": "A"
  }
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `axis` | String | Yes | - | "AP", "DV", or "LR" | Primary growth axis |
| `sensitivity` | Float | Yes | - | 0.0 - 1.0 | Alignment strength (1.0 = fully aligned) |
| `morphogenGradient` | String | No | null | Must exist if provided | Follow morphogen gradient |

**Behavior:**
- Controls direction of cell divisions
- Higher sensitivity = more aligned growth
- Morphogen gradient overrides axis if provided

---

### 6. `mechanics` - Physical Simulation

Parameters for spatial organization and tissue mechanics.

```json
{
  "mechanics": {
    "restLength": 0.02,
    "stiffness": 50.0,
    "damping": 0.9,
    "repulsionRadius": 0.015,
    "repulsionStrength": 100.0,
    "gravity": [0.0, -0.01, 0.0],
    "maxVelocity": 0.1,
    "timeStep": 0.1
  }
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `restLength` | Float | Yes | - | > 0.0 | Preferred distance between cells |
| `stiffness` | Float | Yes | - | > 0.0 | Spring stiffness (higher = more rigid) |
| `damping` | Float | Yes | - | 0.0 - 1.0 | Velocity damping (higher = more damped) |
| `repulsionRadius` | Float | No | restLength * 0.75 | > 0.0 | Minimum distance before repulsion |
| `repulsionStrength` | Float | No | 100.0 | > 0.0 | Strength of repulsion force |
| `gravity` | Array[3] | No | `[0,0,0]` | 3D vector | Gravity vector |
| `maxVelocity` | Float | No | 1.0 | > 0.0 | Clamp to prevent instability |
| `timeStep` | Float | No | 0.1 | 0.0 - 1.0 | Integration time step |

**Typical Values:**
- `restLength`: 0.01 - 0.05 (cell size)
- `stiffness`: 10.0 - 100.0 (tissue rigidity)
- `damping`: 0.8 - 0.95 (stability)
- `timeStep`: 0.05 - 0.2 (smaller = more stable)

**Stability Notes:**
- Higher stiffness requires smaller timeStep
- Higher damping increases stability
- maxVelocity prevents explosive behavior

---

### 7. `render` - Visualization Parameters

Controls how the organism is rendered as a 3D mesh.

```json
{
  "render": {
    "skinThickness": 0.02,
    "subdivisions": 12,
    "algorithm": "metaballs",
    "colors": {
      "stem": [0.8, 0.8, 0.8],
      "fin_cell": [0.3, 0.6, 0.9]
    },
    "materials": {
      "stem": {"roughness": 0.8, "metallic": 0.0}
    }
  }
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `skinThickness` | Float | Yes | - | > 0.0 | Surface mesh thickness |
| `subdivisions` | Integer | Yes | - | 4 - 32 | Mesh smoothness (higher = smoother) |
| `algorithm` | String | No | "metaballs" | "metaballs" or "convex_hull" | Mesh generation algorithm |
| `colors` | Object | Yes | - | RGB 0.0-1.0 | Cell type → color mapping |
| `materials` | Object | No | {} | - | Cell type → material properties |

**Colors:**
- Key: Cell type name (must match differentiation targets)
- Value: `[R, G, B]` array, values 0.0 - 1.0
- At least `stem` color must be defined

**Materials (optional):**
- `roughness`: 0.0 (smooth) - 1.0 (rough)
- `metallic`: 0.0 (non-metallic) - 1.0 (metallic)

**Algorithms:**
- `metaballs`: Smooth organic surfaces (slower, prettier)
- `convex_hull`: Fast convex envelope (faster, simpler)

---

### 8. `development` - Simulation Control (Optional)

Controls when and how the simulation runs.

```json
{
  "development": {
    "maxSteps": 100,
    "stopConditions": {
      "minCells": 10,
      "maxCells": 1000,
      "stabilization": true,
      "stabilizationThreshold": 0.01
    },
    "initialCells": 1,
    "initialPosition": [0.0, 0.0, 0.0],
    "initialType": "stem"
  }
}
```

| Field | Type | Required | Default | Validation | Description |
|-------|------|----------|---------|------------|-------------|
| `maxSteps` | Integer | No | 100 | > 0 | Maximum simulation steps |
| `stopConditions` | Object | No | {} | - | Conditions for early termination |
| `initialCells` | Integer | No | 1 | > 0 | Number of starting cells |
| `initialPosition` | Array[3] | No | `[0,0,0]` | 3D point | Starting position |
| `initialType` | String | No | "stem" | Valid cell type | Starting cell type |

**Stop Conditions:**
- `minCells`: Don't stop before reaching this count
- `maxCells`: Stop if exceeding this count
- `stabilization`: Stop when changes become minimal
- `stabilizationThreshold`: Threshold for considering stable (0.0-1.0)

---

## Validation Rules Summary

### Critical Errors (prevent loading)
1. Missing required fields (`meta.id`, `axes`, `morphogens`, etc.)
2. Invalid value ranges (negative diffusion, stiffness, etc.)
3. Invalid morphogen/axis references
4. Malformed arrays or objects

### Warnings (allow loading with defaults)
1. No organizers defined
2. No differentiation rules
3. Axes not orthogonal
4. Very high/low parameter values
5. Missing optional fields

### Information
1. Using default values for optional fields
2. Normalizing direction vectors
3. Clamping values to valid ranges

---

## Complete Example

See `examples/luca_evo.json` for a complete, working example demonstrating all features.

**Minimal Valid Genome:**

```json
{
  "meta": {"id": "minimal", "generation": 0},
  "axes": {
    "AP": {"direction": [0,1,0]},
    "DV": {"direction": [0,0,1]},
    "LR": {"direction": [1,0,0]}
  },
  "morphogens": {
    "A": {"diffusion": 0.5, "decay": 0.02}
  },
  "organizers": [
    {"type": "source", "morphogen": "A", "pos": [0,0,0], "rate": 1.0, "radius": 0.2}
  ],
  "cellRules": {
    "proliferation": {"morphogen": "A", "threshold": 0.3, "rate": 0.05}
  },
  "mechanics": {
    "restLength": 0.02,
    "stiffness": 50.0,
    "damping": 0.9
  },
  "render": {
    "skinThickness": 0.02,
    "subdivisions": 12,
    "colors": {"stem": [0.8, 0.8, 0.8]}
  }
}
```

---

## Implementation Notes

### Parsing Order
1. Parse `meta` and validate ID
2. Parse `morphogens` (needed for validation)
3. Parse `axes` (needed for polarity)
4. Parse `organizers` (validate morphogen refs)
5. Parse `cellRules` (validate morphogen/axis refs)
6. Parse `mechanics` and `render`
7. Parse optional `development`

### Error Handling
- Use descriptive error messages with JSON path
- Example: `"Error at cellRules.differentiation[0].morphogen: 'X' not found in morphogens"`
- Provide suggestions for common mistakes

### Performance Considerations
- Cache morphogen name → index mappings
- Pre-compute normalized direction vectors
- Validate once during parsing, not during simulation

---

## Version History

- **1.0** (2025-11-16): Initial specification
  - Complete field definitions
  - Validation rules
  - Examples and guidelines

---

## References

- **Tutorial:** `docs/USER_GUIDE.md` (Phase 5.3)
- **Implementation:** `src/core/evo/GenomeEvo.h` (Phase 2.1)
- **Parser:** `src/core/evo/GenomeEvoParser.h` (Phase 2.1)
- **Example:** `examples/luca_evo.json`
