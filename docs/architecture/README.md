# Architecture Diagrams

This directory contains architectural documentation for the PhenoLab Evo-Devo system.

## Planned Diagrams

### Core System (Phase 2)
- **GenomeEvo Structure**: Class diagram showing genome data structures
- **Development Pipeline**: Sequence diagram of GenomeEvo → Embryo → Phenotype flow
- **Cell Relationships**: Class diagram of Cell, Morphogen, and their interactions
- **Embryo Architecture**: Component diagram of Embryo and spatial organization

### Algorithms (Phase 2)
- **Morphogen Diffusion**: Flowchart of diffusion algorithm
- **Cell Division**: Flowchart of proliferation logic
- **Differentiation**: Decision tree for cell type changes
- **Mechanics Simulation**: Flowchart of force calculation and integration

### UI System (Phase 3)
- **Application Architecture**: Component diagram of UI structure
- **User Workflow**: Sequence diagram of typical user interaction
- **Rendering Pipeline**: Flowchart from Embryo to OpenGL rendering

### Evolution System (Phase 4)
- **Population Management**: Class diagram of evolution components
- **Mutation Operations**: Flowchart of genome mutation strategies
- **Fitness Evaluation**: Flowchart of fitness calculation

## Diagram Tools

Diagrams can be created using:
- **Mermaid**: Text-based diagrams (recommended for version control)
- **PlantUML**: UML diagrams from text
- **Draw.io**: Visual editor (export as SVG)
- **ASCII art**: Simple text diagrams for inline documentation

## Example: Mermaid Class Diagram

```mermaid
classDiagram
    class GenomeEvo {
        +MetaData meta
        +Axes axes
        +map~string,Morphogen~ morphogens
        +vector~Organizer~ organizers
        +CellRules cellRules
        +Mechanics mechanics
        +RenderParams render
        +validate() bool
        +toJson() json
    }
    
    class DeveloperEvo {
        -GenomeEvo genome
        -Embryo embryo
        +develop(maxSteps) Phenotype
        -initializeEmbryo()
        -simulateStep()
    }
    
    class Embryo {
        -vector~Cell~ cells
        -map~string,Morphogen~ morphogens
        +step()
        +applyCellRules()
        +applyMechanics()
    }
    
    class Phenotype {
        +vector~Vec3~ vertices
        +vector~int~ triangles
        +vector~Color~ colors
    }
    
    GenomeEvo --> DeveloperEvo : defines
    DeveloperEvo --> Embryo : creates
    DeveloperEvo --> Phenotype : produces
    Embryo --> Phenotype : converted to
```

## Contributing Diagrams

When adding diagrams:
1. Use descriptive filenames: `genomeevo_class_diagram.md`
2. Include both source (`.mmd`, `.puml`) and rendered (`.svg`, `.png`) versions
3. Add a brief description in this README
4. Keep diagrams up-to-date with code changes

## Status

**Phase 1.3**: Directory created, awaiting diagram generation in later phases.
