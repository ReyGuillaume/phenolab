// GenomeEditor.h - Phase 4.2: UI editor for genome editing
#ifndef PHENOLAB_GENOME_EDITOR_H
#define PHENOLAB_GENOME_EDITOR_H

#include "core/Genome.h"
#include "core/Phenotype.h"
#include "renderer/MeshExporter.h"
#include <string>
#include <memory>
#include <functional>

namespace phenolab {

// Forward declarations
class Developer;
class SimpleDeveloper;
class LSystemDeveloper;

enum class DeveloperType {
    Simple,
    LSystem
};

struct EditorParams {
    DeveloperType developerType = DeveloperType::LSystem;
    int seed = 42;
    int meshResolution = 8;
    bool autoRegenerate = false;
};

class GenomeEditor {
public:
    GenomeEditor();
    ~GenomeEditor();

    // Initialisation (appelé après ImGui init)
    void initialize();
    
    // Rendu de l'interface
    void render();
    
    // Charger un génome (JSON ou texte)
    void loadGenome(const std::string& genomeData, bool isJSON = true);
    
    // Obtenir le génome actuel
    const Genome& getCurrentGenome() const { return currentGenome_; }
    
    // Vérifier si un nouveau mesh est disponible
    bool hasPendingMesh() const { return pendingMesh_; }
    
    // Récupérer le mesh généré
    Mesh takeMesh();
    
    // Callbacks
    void setOnGenerate(std::function<void(const Mesh&)> callback) {
        onGenerateCallback_ = callback;
    }

private:
    void renderGenomeEditor();
    void renderControls();
    void renderStats();
    void regenerateMesh();
    void parseGenomeFromEditor();
    
    // Génome et état
    Genome currentGenome_;
    std::string genomeText_;
    char textBuffer_[8192];
    bool genomeValid_;
    std::string parseError_;
    
    // Développeurs
    std::unique_ptr<SimpleDeveloper> simpleDeveloper_;
    std::unique_ptr<LSystemDeveloper> lsystemDeveloper_;
    
    // Paramètres
    EditorParams params_;
    
    // Mesh généré
    Mesh generatedMesh_;
    bool pendingMesh_;
    
    // Stats
    int nodeCount_;
    int vertexCount_;
    int triangleCount_;
    
    // UI state
    bool showStats_;
    bool showHelp_;
    
    // Callback
    std::function<void(const Mesh&)> onGenerateCallback_;
};

} // namespace phenolab

#endif // PHENOLAB_GENOME_EDITOR_H
