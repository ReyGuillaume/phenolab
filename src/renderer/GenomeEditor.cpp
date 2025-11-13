// GenomeEditor.cpp - Phase 4.2: UI editor implementation
#include "renderer/GenomeEditor.h"
#include "developer/SimpleDeveloper.h"
#include "developer/LSystemDeveloper.h"
#include "utils/GenomeFactory.h"
#include <imgui.h>
#include <cstring>
#include <random>

namespace phenolab {

GenomeEditor::GenomeEditor()
    : genomeValid_(false)
    , pendingMesh_(false)
    , nodeCount_(0)
    , vertexCount_(0)
    , triangleCount_(0)
    , showStats_(true)
    , showHelp_(false) {
    
    // Initialiser les developers
    simpleDeveloper_ = std::make_unique<SimpleDeveloper>();
    lsystemDeveloper_ = std::make_unique<LSystemDeveloper>();
    
    // Charger un génome par défaut
    currentGenome_ = GenomeFactory::createLaminariaGenome();
    genomeText_ = currentGenome_.serialize();
    
    // Copier dans le buffer
    std::strncpy(textBuffer_, genomeText_.c_str(), sizeof(textBuffer_) - 1);
    textBuffer_[sizeof(textBuffer_) - 1] = '\0';
    
    genomeValid_ = true;
}

GenomeEditor::~GenomeEditor() = default;

void GenomeEditor::initialize() {
    // Configuration ImGui
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
}

void GenomeEditor::render() {
    renderGenomeEditor();
    renderControls();
    if (showStats_) {
        renderStats();
    }
}

void GenomeEditor::renderGenomeEditor() {
    ImGui::Begin("Genome Editor", nullptr, ImGuiWindowFlags_None);
    
    ImGui::Text("Edit genome below (JSON format):");
    ImGui::Separator();
    
    // Zone de texte pour éditer le génome
    ImGuiInputTextFlags flags = ImGuiInputTextFlags_AllowTabInput;
    if (ImGui::InputTextMultiline("##genome", textBuffer_, sizeof(textBuffer_),
                                   ImVec2(-1.0f, 300.0f), flags)) {
        // Le texte a changé
        if (params_.autoRegenerate) {
            parseGenomeFromEditor();
            if (genomeValid_) {
                regenerateMesh();
            }
        }
    }
    
    // Afficher les erreurs de parsing
    if (!genomeValid_ && !parseError_.empty()) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.3f, 0.3f, 1.0f));
        ImGui::TextWrapped("Error: %s", parseError_.c_str());
        ImGui::PopStyleColor();
    } else if (genomeValid_) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 1.0f, 0.3f, 1.0f));
        ImGui::Text("Genome valid (%zu genes)", currentGenome_.genes.size());
        ImGui::PopStyleColor();
    }
    
    ImGui::Separator();
    
    // Boutons d'action
    if (ImGui::Button("Generate Phenotype", ImVec2(150, 0))) {
        parseGenomeFromEditor();
        if (genomeValid_) {
            regenerateMesh();
        }
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Load Laminaria", ImVec2(120, 0))) {
        currentGenome_ = GenomeFactory::createLaminariaGenome();
        genomeText_ = currentGenome_.serialize();
        std::strncpy(textBuffer_, genomeText_.c_str(), sizeof(textBuffer_) - 1);
        textBuffer_[sizeof(textBuffer_) - 1] = '\0';
        genomeValid_ = true;
        parseError_.clear();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Load Jellyfish", ImVec2(120, 0))) {
        currentGenome_ = GenomeFactory::createJellyfishGenome();
        genomeText_ = currentGenome_.serialize();
        std::strncpy(textBuffer_, genomeText_.c_str(), sizeof(textBuffer_) - 1);
        textBuffer_[sizeof(textBuffer_) - 1] = '\0';
        genomeValid_ = true;
        parseError_.clear();
    }
    
    ImGui::Checkbox("Auto-regenerate", &params_.autoRegenerate);
    ImGui::SameLine();
    ImGui::Checkbox("Show Stats", &showStats_);
    ImGui::SameLine();
    if (ImGui::Button("Help")) {
        showHelp_ = !showHelp_;
    }
    
    if (showHelp_) {
        ImGui::Separator();
        ImGui::TextWrapped(
            "Edit the genome JSON to modify the organism. "
            "Click 'Generate Phenotype' to see changes. "
            "Use preset buttons to load example genomes."
        );
    }
    
    ImGui::End();
}

void GenomeEditor::renderControls() {
    ImGui::Begin("Generation Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    
    // Developer type
    const char* developerTypes[] = { "Simple", "L-System" };
    int currentType = static_cast<int>(params_.developerType);
    if (ImGui::Combo("Developer", &currentType, developerTypes, 2)) {
        params_.developerType = static_cast<DeveloperType>(currentType);
    }
    
    // Seed
    if (ImGui::InputInt("Seed", &params_.seed)) {
        params_.seed = std::max(0, params_.seed);
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Random")) {
        std::random_device rd;
        params_.seed = static_cast<int>(rd() % 10000);
    }
    
    // Mesh resolution
    if (ImGui::SliderInt("Mesh Resolution", &params_.meshResolution, 4, 16)) {
        // Mettre à jour la résolution
    }
    
    ImGui::Separator();
    
    // Informations sur le génome actuel
    if (genomeValid_) {
        ImGui::Text("Genes: %zu", currentGenome_.genes.size());
        ImGui::Text("Gene Blocks: %zu", currentGenome_.geneBlocks.size());
        ImGui::Text("Mutation Rate: %.3f", currentGenome_.mutationRate);
    }
    
    ImGui::End();
}

void GenomeEditor::renderStats() {
    ImGui::Begin("Statistics", &showStats_, ImGuiWindowFlags_AlwaysAutoResize);
    
    ImGui::Text("Phenotype:");
    ImGui::Indent();
    ImGui::Text("Nodes: %d", nodeCount_);
    ImGui::Unindent();
    
    ImGui::Separator();
    
    ImGui::Text("Mesh:");
    ImGui::Indent();
    ImGui::Text("Vertices: %d", vertexCount_);
    ImGui::Text("Triangles: %d", triangleCount_);
    ImGui::Unindent();
    
    ImGui::End();
}

void GenomeEditor::parseGenomeFromEditor() {
    genomeText_ = std::string(textBuffer_);
    
    Genome newGenome;
    if (newGenome.deserialize(genomeText_)) {
        currentGenome_ = newGenome;
        genomeValid_ = true;
        parseError_.clear();
    } else {
        genomeValid_ = false;
        parseError_ = "Invalid JSON format";
    }
}

void GenomeEditor::regenerateMesh() {
    if (!genomeValid_) return;
    
    // Générer le phénotype
    std::mt19937 rng(static_cast<unsigned int>(params_.seed));
    
    Developer* developer = nullptr;
    if (params_.developerType == DeveloperType::Simple) {
        developer = simpleDeveloper_.get();
    } else {
        developer = lsystemDeveloper_.get();
    }
    
    Phenotype phenotype = developer->develop(currentGenome_, rng);
    nodeCount_ = static_cast<int>(phenotype.nodes.size());
    
    // Générer le mesh
    MeshExporter exporter;
    exporter.setResolution(params_.meshResolution);
    generatedMesh_ = exporter.generateMesh(phenotype);
    
    vertexCount_ = static_cast<int>(generatedMesh_.getVertexCount());
    triangleCount_ = static_cast<int>(generatedMesh_.getTriangleCount());
    
    pendingMesh_ = true;
    
    // Appeler le callback si défini
    if (onGenerateCallback_) {
        onGenerateCallback_(generatedMesh_);
    }
}

void GenomeEditor::loadGenome(const std::string& genomeData, bool isJSON) {
    Genome newGenome;
    bool success = isJSON ? newGenome.deserialize(genomeData) 
                          : newGenome.deserializeText(genomeData);
    
    if (success) {
        currentGenome_ = newGenome;
        genomeText_ = isJSON ? genomeData : currentGenome_.serialize();
        
        std::strncpy(textBuffer_, genomeText_.c_str(), sizeof(textBuffer_) - 1);
        textBuffer_[sizeof(textBuffer_) - 1] = '\0';
        
        genomeValid_ = true;
        parseError_.clear();
    } else {
        genomeValid_ = false;
        parseError_ = "Failed to parse genome";
    }
}

Mesh GenomeEditor::takeMesh() {
    pendingMesh_ = false;
    return generatedMesh_;
}

} // namespace phenolab
