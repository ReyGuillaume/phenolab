#include "GenomeEvo.h"
#include <cmath>
#include <sstream>
#include <algorithm>

namespace phenolab {

// ============================================================================
// Vec3 implementation
// ============================================================================

float Vec3::length() const {
    return std::sqrt(x * x + y * y + z * z);
}

Vec3 Vec3::normalized() const {
    float len = length();
    if (len < 1e-6f) return Vec3(0, 1, 0);  // Default to Y-up if zero vector
    return Vec3(x / len, y / len, z / len);
}

// ============================================================================
// GenomeEvo validation
// ============================================================================

bool GenomeEvo::validate(std::string& errorMsg) const {
    std::ostringstream oss;

    // Check required fields
    if (meta.id.empty()) {
        errorMsg = "meta.id is required and cannot be empty";
        return false;
    }

    if (meta.generation < 0) {
        errorMsg = "meta.generation must be >= 0";
        return false;
    }

    if (morphogens.empty()) {
        errorMsg = "At least one morphogen must be defined";
        return false;
    }

    // Validate morphogen references
    if (!validateMorphogenReferences(errorMsg)) {
        return false;
    }

    // Validate axis references
    if (!validateAxisReferences(errorMsg)) {
        return false;
    }

    // Validate numeric bounds
    if (!validateNumericBounds(errorMsg)) {
        return false;
    }

    // Validate cell types
    if (!validateCellTypes(errorMsg)) {
        return false;
    }

    return true;
}

bool GenomeEvo::validateMorphogenReferences(std::string& errorMsg) const {
    // Check organizers reference valid morphogens
    for (size_t i = 0; i < organizers.size(); ++i) {
        const auto& org = organizers[i];
        if (morphogens.find(org.morphogen) == morphogens.end()) {
            std::ostringstream oss;
            oss << "organizers[" << i << "].morphogen '" << org.morphogen 
                << "' not found in morphogens";
            errorMsg = oss.str();
            return false;
        }
    }

    // Check proliferation rule
    if (!cellRules.proliferation.morphogen.empty()) {
        if (morphogens.find(cellRules.proliferation.morphogen) == morphogens.end()) {
            errorMsg = "cellRules.proliferation.morphogen '" + 
                       cellRules.proliferation.morphogen + "' not found in morphogens";
            return false;
        }
    }

    // Check differentiation rules
    for (size_t i = 0; i < cellRules.differentiation.size(); ++i) {
        const auto& rule = cellRules.differentiation[i];
        
        // Simple rule
        if (rule.isSimpleRule()) {
            if (morphogens.find(rule.morphogen) == morphogens.end()) {
                std::ostringstream oss;
                oss << "cellRules.differentiation[" << i << "].morphogen '" 
                    << rule.morphogen << "' not found in morphogens";
                errorMsg = oss.str();
                return false;
            }
        }
        
        // Complex rule
        if (rule.isComplexRule()) {
            for (size_t j = 0; j < rule.conditions.size(); ++j) {
                const auto& cond = rule.conditions[j];
                if (morphogens.find(cond.morphogen) == morphogens.end()) {
                    std::ostringstream oss;
                    oss << "cellRules.differentiation[" << i << "].conditions[" << j 
                        << "].morphogen '" << cond.morphogen << "' not found in morphogens";
                    errorMsg = oss.str();
                    return false;
                }
            }
        }
    }

    // Check polarity rule morphogen gradient (optional)
    if (!cellRules.polarity.morphogenGradient.empty()) {
        if (morphogens.find(cellRules.polarity.morphogenGradient) == morphogens.end()) {
            errorMsg = "cellRules.polarity.morphogenGradient '" + 
                       cellRules.polarity.morphogenGradient + "' not found in morphogens";
            return false;
        }
    }

    return true;
}

bool GenomeEvo::validateAxisReferences(std::string& errorMsg) const {
    const std::string& axisName = cellRules.polarity.axis;
    if (axisName != "AP" && axisName != "DV" && axisName != "LR") {
        errorMsg = "cellRules.polarity.axis must be 'AP', 'DV', or 'LR', got '" + axisName + "'";
        return false;
    }
    return true;
}

bool GenomeEvo::validateNumericBounds(std::string& errorMsg) const {
    // Morphogens
    for (const auto& [name, morph] : morphogens) {
        if (morph.diffusion < 0.0f || morph.diffusion > 1.0f) {
            errorMsg = "morphogens['" + name + "'].diffusion must be in [0.0, 1.0]";
            return false;
        }
        if (morph.decay < 0.0f || morph.decay > 1.0f) {
            errorMsg = "morphogens['" + name + "'].decay must be in [0.0, 1.0]";
            return false;
        }
        if (morph.production < 0.0f) {
            errorMsg = "morphogens['" + name + "'].production must be >= 0.0";
            return false;
        }
    }

    // Organizers
    for (size_t i = 0; i < organizers.size(); ++i) {
        const auto& org = organizers[i];
        if (org.rate <= 0.0f) {
            std::ostringstream oss;
            oss << "organizers[" << i << "].rate must be > 0.0";
            errorMsg = oss.str();
            return false;
        }
        if (org.radius <= 0.0f) {
            std::ostringstream oss;
            oss << "organizers[" << i << "].radius must be > 0.0";
            errorMsg = oss.str();
            return false;
        }
    }

    // Proliferation
    if (cellRules.proliferation.threshold < 0.0f || cellRules.proliferation.threshold > 1.0f) {
        errorMsg = "cellRules.proliferation.threshold must be in [0.0, 1.0]";
        return false;
    }
    if (cellRules.proliferation.rate < 0.0f || cellRules.proliferation.rate > 1.0f) {
        errorMsg = "cellRules.proliferation.rate must be in [0.0, 1.0]";
        return false;
    }

    // Differentiation
    for (size_t i = 0; i < cellRules.differentiation.size(); ++i) {
        const auto& rule = cellRules.differentiation[i];
        if (rule.probability < 0.0f || rule.probability > 1.0f) {
            std::ostringstream oss;
            oss << "cellRules.differentiation[" << i << "].probability must be in [0.0, 1.0]";
            errorMsg = oss.str();
            return false;
        }
        
        if (rule.isSimpleRule()) {
            if (rule.min < 0.0f || rule.min > 1.0f) {
                std::ostringstream oss;
                oss << "cellRules.differentiation[" << i << "].min must be in [0.0, 1.0]";
                errorMsg = oss.str();
                return false;
            }
            if (rule.max < 0.0f || rule.max > 1.0f) {
                std::ostringstream oss;
                oss << "cellRules.differentiation[" << i << "].max must be in [0.0, 1.0]";
                errorMsg = oss.str();
                return false;
            }
            if (rule.min >= rule.max) {
                std::ostringstream oss;
                oss << "cellRules.differentiation[" << i << "].min must be < max";
                errorMsg = oss.str();
                return false;
            }
        }
        
        if (rule.isComplexRule()) {
            for (size_t j = 0; j < rule.conditions.size(); ++j) {
                const auto& cond = rule.conditions[j];
                if (cond.min < 0.0f || cond.min > 1.0f) {
                    std::ostringstream oss;
                    oss << "cellRules.differentiation[" << i << "].conditions[" << j 
                        << "].min must be in [0.0, 1.0]";
                    errorMsg = oss.str();
                    return false;
                }
                if (cond.max < 0.0f || cond.max > 1.0f) {
                    std::ostringstream oss;
                    oss << "cellRules.differentiation[" << i << "].conditions[" << j 
                        << "].max must be in [0.0, 1.0]";
                    errorMsg = oss.str();
                    return false;
                }
                if (cond.min >= cond.max) {
                    std::ostringstream oss;
                    oss << "cellRules.differentiation[" << i << "].conditions[" << j 
                        << "].min must be < max";
                    errorMsg = oss.str();
                    return false;
                }
            }
        }
    }

    // Polarity
    if (cellRules.polarity.sensitivity < 0.0f || cellRules.polarity.sensitivity > 1.0f) {
        errorMsg = "cellRules.polarity.sensitivity must be in [0.0, 1.0]";
        return false;
    }

    // Mechanics
    if (mechanics.restLength <= 0.0f) {
        errorMsg = "mechanics.restLength must be > 0.0";
        return false;
    }
    if (mechanics.stiffness <= 0.0f) {
        errorMsg = "mechanics.stiffness must be > 0.0";
        return false;
    }
    if (mechanics.damping < 0.0f || mechanics.damping > 1.0f) {
        errorMsg = "mechanics.damping must be in [0.0, 1.0]";
        return false;
    }
    if (mechanics.maxVelocity <= 0.0f) {
        errorMsg = "mechanics.maxVelocity must be > 0.0";
        return false;
    }
    if (mechanics.timeStep <= 0.0f || mechanics.timeStep > 1.0f) {
        errorMsg = "mechanics.timeStep must be in (0.0, 1.0]";
        return false;
    }

    // Render
    if (render.skinThickness <= 0.0f) {
        errorMsg = "render.skinThickness must be > 0.0";
        return false;
    }
    if (render.subdivisions < 4 || render.subdivisions > 32) {
        errorMsg = "render.subdivisions must be in [4, 32]";
        return false;
    }

    return true;
}

bool GenomeEvo::validateCellTypes(std::string& errorMsg) const {
    // Check that all differentiation targets have colors defined
    for (size_t i = 0; i < cellRules.differentiation.size(); ++i) {
        const std::string& target = cellRules.differentiation[i].target;
        if (render.colors.find(target) == render.colors.end()) {
            std::ostringstream oss;
            oss << "cellRules.differentiation[" << i << "].target '" << target 
                << "' has no color defined in render.colors";
            errorMsg = oss.str();
            return false;
        }
    }

    // Check that stem color is defined
    if (render.colors.find("stem") == render.colors.end()) {
        errorMsg = "render.colors must define 'stem' color";
        return false;
    }

    return true;
}

std::vector<std::string> GenomeEvo::getWarnings() const {
    std::vector<std::string> warnings;

    // Warning if no organizers
    if (organizers.empty()) {
        warnings.push_back("No organizers defined - morphogens will not be produced");
    }

    // Warning if no differentiation rules
    if (cellRules.differentiation.empty()) {
        warnings.push_back("No differentiation rules - all cells will remain stem cells");
    }

    // Warning if axes not orthogonal
    Vec3 ap = axes.AP.direction.normalized();
    Vec3 dv = axes.DV.direction.normalized();
    Vec3 lr = axes.LR.direction.normalized();
    
    float dot_ap_dv = ap.x * dv.x + ap.y * dv.y + ap.z * dv.z;
    float dot_ap_lr = ap.x * lr.x + ap.y * lr.y + ap.z * lr.z;
    float dot_dv_lr = dv.x * lr.x + dv.y * lr.y + dv.z * lr.z;
    
    if (std::abs(dot_ap_dv) > 0.1f || std::abs(dot_ap_lr) > 0.1f || std::abs(dot_dv_lr) > 0.1f) {
        warnings.push_back("Body axes are not orthogonal - may cause unexpected behavior");
    }

    // Warning for extreme parameter values
    for (const auto& [name, morph] : morphogens) {
        if (morph.diffusion < 0.1f) {
            warnings.push_back("Morphogen '" + name + "' has very low diffusion (< 0.1)");
        }
        if (morph.decay < 0.005f) {
            warnings.push_back("Morphogen '" + name + "' has very low decay (< 0.005)");
        }
    }

    return warnings;
}

// ============================================================================
// JSON serialization
// ============================================================================

nlohmann::json GenomeEvo::toJson() const {
    using json = nlohmann::json;
    json j;

    // Meta
    j["meta"] = {
        {"id", meta.id},
        {"generation", meta.generation},
        {"parents", meta.parents},
        {"description", meta.description},
        {"author", meta.author},
        {"date", meta.date}
    };

    // Axes
    j["axes"] = {
        {"AP", {
            {"source", {axes.AP.source.x, axes.AP.source.y, axes.AP.source.z}},
            {"direction", {axes.AP.direction.x, axes.AP.direction.y, axes.AP.direction.z}}
        }},
        {"DV", {
            {"direction", {axes.DV.direction.x, axes.DV.direction.y, axes.DV.direction.z}}
        }},
        {"LR", {
            {"direction", {axes.LR.direction.x, axes.LR.direction.y, axes.LR.direction.z}}
        }}
    };

    // Morphogens
    json morphJson = json::object();
    for (const auto& [name, morph] : morphogens) {
        morphJson[name] = {
            {"diffusion", morph.diffusion},
            {"decay", morph.decay},
            {"production", morph.production}
        };
    }
    j["morphogens"] = morphJson;

    // Organizers
    json orgJson = json::array();
    for (const auto& org : organizers) {
        orgJson.push_back({
            {"type", org.type == Organizer::Type::SOURCE ? "source" : "sink"},
            {"morphogen", org.morphogen},
            {"pos", {org.pos.x, org.pos.y, org.pos.z}},
            {"rate", org.rate},
            {"radius", org.radius}
        });
    }
    j["organizers"] = orgJson;

    // Cell Rules
    json cellRulesJson;
    
    // Proliferation
    json prolif = {
        {"morphogen", cellRules.proliferation.morphogen},
        {"threshold", cellRules.proliferation.threshold},
        {"rate", cellRules.proliferation.rate}
    };
    if (cellRules.proliferation.maxDivisions > 0) {
        prolif["maxDivisions"] = cellRules.proliferation.maxDivisions;
    }
    cellRulesJson["proliferation"] = prolif;
    
    // Differentiation
    json diffJson = json::array();
    for (const auto& rule : cellRules.differentiation) {
        json ruleJson = {{"target", rule.target}};
        
        if (rule.isSimpleRule()) {
            ruleJson["morphogen"] = rule.morphogen;
            ruleJson["min"] = rule.min;
            ruleJson["max"] = rule.max;
        }
        
        if (rule.isComplexRule()) {
            json condArray = json::array();
            for (const auto& cond : rule.conditions) {
                condArray.push_back({
                    {"morphogen", cond.morphogen},
                    {"min", cond.min},
                    {"max", cond.max}
                });
            }
            ruleJson["conditions"] = condArray;
        }
        
        if (rule.probability < 1.0f) {
            ruleJson["probability"] = rule.probability;
        }
        
        diffJson.push_back(ruleJson);
    }
    cellRulesJson["differentiation"] = diffJson;
    
    // Polarity
    json polarityJson = {
        {"axis", cellRules.polarity.axis},
        {"sensitivity", cellRules.polarity.sensitivity}
    };
    if (!cellRules.polarity.morphogenGradient.empty()) {
        polarityJson["morphogenGradient"] = cellRules.polarity.morphogenGradient;
    }
    cellRulesJson["polarity"] = polarityJson;
    
    j["cellRules"] = cellRulesJson;

    // Mechanics
    j["mechanics"] = {
        {"restLength", mechanics.restLength},
        {"stiffness", mechanics.stiffness},
        {"damping", mechanics.damping},
        {"repulsionRadius", mechanics.repulsionRadius},
        {"repulsionStrength", mechanics.repulsionStrength},
        {"gravity", {mechanics.gravity.x, mechanics.gravity.y, mechanics.gravity.z}},
        {"maxVelocity", mechanics.maxVelocity},
        {"timeStep", mechanics.timeStep}
    };

    // Render
    json colorsJson = json::object();
    for (const auto& [type, color] : render.colors) {
        colorsJson[type] = {color.r, color.g, color.b};
    }
    
    json materialsJson = json::object();
    for (const auto& [type, mat] : render.materials) {
        materialsJson[type] = {
            {"roughness", mat.roughness},
            {"metallic", mat.metallic}
        };
    }
    
    j["render"] = {
        {"skinThickness", render.skinThickness},
        {"subdivisions", render.subdivisions},
        {"algorithm", render.algorithm},
        {"colors", colorsJson},
        {"materials", materialsJson}
    };

    // Development (optional)
    if (development.has_value()) {
        const auto& dev = development.value();
        j["development"] = {
            {"maxSteps", dev.maxSteps},
            {"stopConditions", {
                {"minCells", dev.stopConditions.minCells},
                {"maxCells", dev.stopConditions.maxCells},
                {"stabilization", dev.stopConditions.stabilization},
                {"stabilizationThreshold", dev.stopConditions.stabilizationThreshold}
            }},
            {"initialCells", dev.initialCells},
            {"initialPosition", {dev.initialPosition.x, dev.initialPosition.y, dev.initialPosition.z}},
            {"initialType", dev.initialType}
        };
    }

    return j;
}

GenomeEvo GenomeEvo::fromJson(const nlohmann::json& j) {
    GenomeEvo genome;

    // Meta
    genome.meta.id = j.at("meta").at("id").get<std::string>();
    genome.meta.generation = j.at("meta").at("generation").get<int>();
    
    if (j.at("meta").contains("parents")) {
        genome.meta.parents = j.at("meta").at("parents").get<std::vector<std::string>>();
    }
    if (j.at("meta").contains("description")) {
        genome.meta.description = j.at("meta").at("description").get<std::string>();
    }
    if (j.at("meta").contains("author")) {
        genome.meta.author = j.at("meta").at("author").get<std::string>();
    }
    if (j.at("meta").contains("date")) {
        genome.meta.date = j.at("meta").at("date").get<std::string>();
    }

    // Axes
    auto axesJson = j.at("axes");
    
    auto apJson = axesJson.at("AP");
    if (apJson.contains("source")) {
        auto src = apJson.at("source");
        genome.axes.AP.source = Vec3(src[0], src[1], src[2]);
    }
    auto apDir = apJson.at("direction");
    genome.axes.AP.direction = Vec3(apDir[0], apDir[1], apDir[2]).normalized();
    
    auto dvDir = axesJson.at("DV").at("direction");
    genome.axes.DV.direction = Vec3(dvDir[0], dvDir[1], dvDir[2]).normalized();
    
    auto lrDir = axesJson.at("LR").at("direction");
    genome.axes.LR.direction = Vec3(lrDir[0], lrDir[1], lrDir[2]).normalized();

    // Morphogens
    auto morphJson = j.at("morphogens");
    for (auto it = morphJson.begin(); it != morphJson.end(); ++it) {
        MorphogenDef morph;
        morph.diffusion = it.value().at("diffusion").get<float>();
        morph.decay = it.value().at("decay").get<float>();
        morph.production = it.value().value("production", 0.0f);
        genome.morphogens[it.key()] = morph;
    }

    // Organizers
    for (const auto& orgJson : j.at("organizers")) {
        Organizer org;
        std::string typeStr = orgJson.at("type").get<std::string>();
        org.type = (typeStr == "source") ? Organizer::Type::SOURCE : Organizer::Type::SINK;
        org.morphogen = orgJson.at("morphogen").get<std::string>();
        auto pos = orgJson.at("pos");
        org.pos = Vec3(pos[0], pos[1], pos[2]);
        org.rate = orgJson.at("rate").get<float>();
        org.radius = orgJson.at("radius").get<float>();
        genome.organizers.push_back(org);
    }

    // Cell Rules
    auto cellRulesJson = j.at("cellRules");
    
    // Proliferation
    auto prolifJson = cellRulesJson.at("proliferation");
    genome.cellRules.proliferation.morphogen = prolifJson.at("morphogen").get<std::string>();
    genome.cellRules.proliferation.threshold = prolifJson.at("threshold").get<float>();
    genome.cellRules.proliferation.rate = prolifJson.at("rate").get<float>();
    genome.cellRules.proliferation.maxDivisions = prolifJson.value("maxDivisions", -1);
    
    // Differentiation
    if (cellRulesJson.contains("differentiation")) {
        for (const auto& ruleJson : cellRulesJson.at("differentiation")) {
            DifferentiationRule rule;
            rule.target = ruleJson.at("target").get<std::string>();
            
            // Simple rule
            if (ruleJson.contains("morphogen")) {
                rule.morphogen = ruleJson.at("morphogen").get<std::string>();
                rule.min = ruleJson.at("min").get<float>();
                rule.max = ruleJson.at("max").get<float>();
            }
            
            // Complex rule
            if (ruleJson.contains("conditions")) {
                for (const auto& condJson : ruleJson.at("conditions")) {
                    MorphogenCondition cond;
                    cond.morphogen = condJson.at("morphogen").get<std::string>();
                    cond.min = condJson.at("min").get<float>();
                    cond.max = condJson.at("max").get<float>();
                    rule.conditions.push_back(cond);
                }
            }
            
            rule.probability = ruleJson.value("probability", 1.0f);
            genome.cellRules.differentiation.push_back(rule);
        }
    }
    
    // Polarity
    auto polarityJson = cellRulesJson.at("polarity");
    genome.cellRules.polarity.axis = polarityJson.at("axis").get<std::string>();
    genome.cellRules.polarity.sensitivity = polarityJson.at("sensitivity").get<float>();
    if (polarityJson.contains("morphogenGradient")) {
        genome.cellRules.polarity.morphogenGradient = polarityJson.at("morphogenGradient").get<std::string>();
    }

    // Mechanics
    auto mechJson = j.at("mechanics");
    genome.mechanics.restLength = mechJson.at("restLength").get<float>();
    genome.mechanics.stiffness = mechJson.at("stiffness").get<float>();
    genome.mechanics.damping = mechJson.at("damping").get<float>();
    genome.mechanics.repulsionRadius = mechJson.value("repulsionRadius", genome.mechanics.restLength * 0.75f);
    genome.mechanics.repulsionStrength = mechJson.value("repulsionStrength", 100.0f);
    
    if (mechJson.contains("gravity")) {
        auto grav = mechJson.at("gravity");
        genome.mechanics.gravity = Vec3(grav[0], grav[1], grav[2]);
    }
    
    genome.mechanics.maxVelocity = mechJson.value("maxVelocity", 1.0f);
    genome.mechanics.timeStep = mechJson.value("timeStep", 0.1f);

    // Render
    auto renderJson = j.at("render");
    genome.render.skinThickness = renderJson.at("skinThickness").get<float>();
    genome.render.subdivisions = renderJson.at("subdivisions").get<int>();
    genome.render.algorithm = renderJson.value("algorithm", "metaballs");
    
    for (auto it = renderJson.at("colors").begin(); it != renderJson.at("colors").end(); ++it) {
        auto colorArray = it.value();
        genome.render.colors[it.key()] = Color(colorArray[0], colorArray[1], colorArray[2]);
    }
    
    if (renderJson.contains("materials")) {
        for (auto it = renderJson.at("materials").begin(); it != renderJson.at("materials").end(); ++it) {
            MaterialProps mat;
            mat.roughness = it.value().at("roughness").get<float>();
            mat.metallic = it.value().at("metallic").get<float>();
            genome.render.materials[it.key()] = mat;
        }
    }

    // Development (optional)
    if (j.contains("development")) {
        Development dev;
        auto devJson = j.at("development");
        
        dev.maxSteps = devJson.value("maxSteps", 100);
        
        if (devJson.contains("stopConditions")) {
            auto stopJson = devJson.at("stopConditions");
            dev.stopConditions.minCells = stopJson.value("minCells", 1);
            dev.stopConditions.maxCells = stopJson.value("maxCells", 1000);
            dev.stopConditions.stabilization = stopJson.value("stabilization", false);
            dev.stopConditions.stabilizationThreshold = stopJson.value("stabilizationThreshold", 0.01f);
        }
        
        dev.initialCells = devJson.value("initialCells", 1);
        
        if (devJson.contains("initialPosition")) {
            auto pos = devJson.at("initialPosition");
            dev.initialPosition = Vec3(pos[0], pos[1], pos[2]);
        }
        
        dev.initialType = devJson.value("initialType", "stem");
        
        genome.development = dev;
    }

    return genome;
}

} // namespace phenolab
