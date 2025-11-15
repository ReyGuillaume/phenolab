/**
 * @file SimpleDeveloper.h
 * @brief Implémentation basique du Developer (Phase 4.1)
 */

#pragma once

#include "Developer.h"

namespace PhenoLab {

/**
 * @brief Structures auxiliaires pour génération géométrique
 */

/**
 * @brief Représente un segment de spine entre deux nodes
 */
struct SpineSegment {
    Vec3 startPos;
    Vec3 endPos;
    double startRadius;
    double endRadius;
    Vec3 direction;  ///< Direction normalisée du segment
    double length;   ///< Longueur du segment
};

/**
 * @brief Représente un mesh d'attachment avec sa position locale
 */
struct AppendixMesh {
    std::vector<Vec3> vertices;
    std::vector<Vec3> normals;
    std::vector<Color> colors;
    std::vector<uint32_t> indices;
    Vec3 attachmentPoint;  ///< Point d'attache sur le spine
    Vec3 orientation;      ///< Direction de l'appendice
};

/**
 * @brief Représente une branche dans la hiérarchie de spine (Phase 4.2)
 */
struct BranchSegment {
    int parentNodeIndex = -1;  ///< Index du node parent dans le spine principal
    int depth = 0;             ///< Profondeur dans l'arbre de branches
    Vec3 branchDirection;      ///< Direction de la branche
    double angle = 0.0;        ///< Angle par rapport au spine parent
    std::vector<SpineNode> nodes;  ///< Nodes de cette branche
};

/**
 * @brief Implémentation basique : génère cylindres pour spines et plans pour attachments
 */
class SimpleDeveloper : public Developer {
public:
    SimpleDeveloper() = default;
    
    /**
     * @brief Développe un genome en phénotype avec géométrie basique
     * @param genome Le genome à développer
     * @return Phenotype avec cylindres et plans
     */
    Phenotype develop(const Genome& genome) override;
    
private:
    /**
     * @brief Génère un cylindre simple pour un segment de spine
     * @param segment Le segment à générer
     * @param radialSegments Nombre de segments radiaux (défaut: 8)
     * @return Phenotype contenant le cylindre
     */
    Phenotype generateCylinder(const SpineSegment& segment, int radialSegments = 8);
    
    /**
     * @brief Génère un plan simple pour un attachment
     * @param attachment L'attachment à générer
     * @param parentPos Position du node parent
     * @return Phenotype contenant le plan
     */
    Phenotype generatePlane(const Attachment& attachment, const Vec3& parentPos);
    
    // ========== Phase 4.2 : Advanced Spine Geometry ==========
    
    /**
     * @brief Génère géométrie avancée pour un spine avec courbure et branching
     * @param spine Le spine à générer
     * @return Phenotype contenant la géométrie complète du spine
     */
    Phenotype generateSpineGeometry(const Spine& spine);
    
    /**
     * @brief Interpole une position sur une courbe de Catmull-Rom
     * @param p0 Point de contrôle avant
     * @param p1 Point de début du segment
     * @param p2 Point de fin du segment
     * @param p3 Point de contrôle après
     * @param t Paramètre d'interpolation [0,1]
     * @return Position interpolée sur la courbe
     */
    Vec3 catmullRomInterpolate(const Vec3& p0, const Vec3& p1, const Vec3& p2, const Vec3& p3, double t) const;
    
    /**
     * @brief Génère des branches pour un node selon GrowthRules
     * @param spine Le spine parent
     * @param nodeIndex Index du node parent
     * @param depth Profondeur actuelle de récursion
     * @return Liste des branches générées
     */
    std::vector<BranchSegment> generateBranches(const Spine& spine, int nodeIndex, int depth);
    
    /**
     * @brief Génère un cylindre courbé le long d'une courbe
     * @param points Points de la courbe interpolée
     * @param radii Rayons aux points correspondants
     * @param radialSegments Nombre de segments radiaux
     * @param color Couleur du cylindre
     * @return Phenotype contenant le cylindre courbé
     */
    Phenotype generateCurvedCylinder(const std::vector<Vec3>& points, 
                                     const std::vector<double>& radii,
                                     int radialSegments, 
                                     const Color& color);
    
    /**
     * @brief Calcule des normales par averaging des faces adjacentes
     * @param vertices Liste des vertices
     * @param indices Liste des indices de triangles
     * @return Liste des normales calculées
     */
    std::vector<Vec3> calculateSmoothNormals(const std::vector<Vec3>& vertices, 
                                              const std::vector<uint32_t>& indices) const;
    
    // ========== Phase 4.3 : Advanced Attachment Geometry ==========
    
    /**
     * @brief Génère géométrie avancée pour un attachment (planar ou cylindrical)
     * @param attachment L'attachment à générer
     * @param parentNodePos Position 3D du node parent
     * @param parentRadius Rayon du node parent
     * @return Phenotype contenant la géométrie de l'attachment
     */
    Phenotype generateAttachmentGeometry(const Attachment& attachment, 
                                         const Vec3& parentNodePos,
                                         double parentRadius);
    
    /**
     * @brief Génère un quad subdivisé pour attachment planar
     * @param attachment L'attachment planar
     * @param basePos Position de base (sur le spine)
     * @param orientation Direction principale de l'attachment
     * @return Phenotype contenant le quad subdivisé
     */
    Phenotype generatePlanarAttachment(const Attachment& attachment,
                                       const Vec3& basePos,
                                       const Vec3& orientation);
    
    /**
     * @brief Génère un cylindre allongé pour attachment cylindrical
     * @param attachment L'attachment cylindrical
     * @param basePos Position de base (sur le spine)
     * @param orientation Direction du cylindre
     * @return Phenotype contenant le cylindre avec caps
     */
    Phenotype generateCylindricalAttachment(const Attachment& attachment,
                                            const Vec3& basePos,
                                            const Vec3& orientation);
    
    /**
     * @brief Trouve la position 3D d'un node dans un spine
     * @param spine Le spine contenant le node
     * @param nodeIndex Index du node recherché
     * @param outPos Position du node (output)
     * @param outRadius Rayon du node (output)
     * @return true si le node existe, false sinon
     */
    bool findNodeInSpine(const Spine& spine, int nodeIndex, Vec3& outPos, double& outRadius) const;
    
    // ========== Phase 4.4 : Organizer Influence ==========
    
    /**
     * @brief Applique l'influence des organizers sur la géométrie du phénotype
     * @param phenotype Le phénotype à déformer (modifié in-place)
     * @param genome Le genome contenant les organizers
     * 
     * Pour chaque vertex, calcule la distance aux organizers et applique une influence
     * basée sur radius, intensity, et falloff. Les influences multiples sont accumulées.
     */
    void applyOrganizerInfluence(Phenotype& phenotype, const Genome& genome);
    
    /**
     * @brief Calcule l'influence d'un organizer sur un point donné
     * @param point Position du vertex
     * @param organizer L'organizer source d'influence
     * @return Facteur d'influence [0,1] basé sur distance et falloff
     */
    double calculateOrganizerInfluence(const Vec3& point, const Organizer& organizer) const;
    
    /**
     * @brief Calcule la fonction de falloff (décroissance de l'influence avec la distance)
     * @param distance Distance normalisée par le radius [0,∞)
     * @param falloff Paramètre de falloff de l'organizer
     * @return Facteur de falloff [0,1]
     */
    double calculateFalloff(double distance, double falloff) const;
    
    // ========== Phase 4.5 : Physical Constraints ==========
    
    /**
     * @brief Applique les contraintes physiques sur le phénotype
     * @param phenotype Le phénotype à contraindre (modifié in-place)
     * @param genome Le genome contenant les contraintes physiques
     * 
     * Valide et corrige la géométrie selon rigidity, elasticity, maxBendAngle.
     * Ajuste l'épaisseur visuelle selon rigidity. Détecte configurations impossibles.
     */
    void applyPhysicalConstraints(Phenotype& phenotype, const Genome& genome);
    
    /**
     * @brief Calcule l'angle de courbure entre trois points consécutifs
     * @param p0 Point précédent
     * @param p1 Point central
     * @param p2 Point suivant
     * @return Angle en degrés [0, 180]
     */
    double calculateBendAngle(const Vec3& p0, const Vec3& p1, const Vec3& p2) const;
    
    /**
     * @brief Ajuste les vertices pour respecter maxBendAngle
     * @param vertices Liste des vertices à corriger
     * @param maxBendAngle Angle maximal de pliage en degrés
     * @return Nombre de corrections appliquées
     */
    int correctBendAngles(std::vector<Vec3>& vertices, double maxBendAngle);
    
    /**
     * @brief Applique un scaling radial basé sur rigidity (visual thickness)
     * @param phenotype Le phénotype à modifier
     * @param rigidity Facteur de rigidité [0,1]
     * 
     * Plus rigidity est élevée, plus les vertices sont écartés du centre (épaississement)
     */
    void applyRigidityScaling(Phenotype& phenotype, double rigidity);
    
    /**
     * @brief Vérifie la validité des contraintes physiques
     * @param constraints Les contraintes à valider
     * @return Message d'avertissement si configuration suspecte, chaîne vide sinon
     */
    std::string validateConstraints(const PhysicalConstraints& constraints) const;
    
    // ========== Phase 4.6 : Appearance Application ==========
    
    /**
     * @brief Applique l'apparence (couleurs, matériaux) au phénotype
     * @param phenotype Le phénotype à colorer
     * @param genome Le genome contenant les définitions d'apparence
     * 
     * Pour chaque vertex, assigne couleur de base avec variation procédurale,
     * stocke roughness et metallic pour le rendu PBR.
     */
    void applyAppearance(Phenotype& phenotype, const Genome& genome);
    
    /**
     * @brief Applique une variation de couleur procédurale à une couleur de base
     * @param baseColor Couleur de base RGB
     * @param variation Facteur de variation [0,1]
     * @param seed Seed pour variation reproductible
     * @return Couleur variée
     */
    Color applyColorVariation(const Color& baseColor, double variation, uint32_t seed) const;
    
    /**
     * @brief Génère un nombre pseudo-aléatoire simple et rapide
     * @param seed Seed d'entrée
     * @return Valeur entre 0 et 1
     */
    double simpleRandom(uint32_t seed) const;
    
    // Paramètres de génération
    static constexpr int MAX_BRANCH_DEPTH = 3;  ///< Limite de profondeur de récursion
    static constexpr int MIN_SUBDIVISION = 4;   ///< Nombre minimum de subdivisions par segment
    static constexpr int MAX_SUBDIVISION = 32;  ///< Nombre maximum de subdivisions
    static constexpr int PLANAR_SUBDIVISIONS = 2;  ///< Subdivisions pour attachments planaires
    static constexpr double MAX_ORGANIZER_INFLUENCE = 2.0;  ///< Influence maximale cumulée (clamp)
    static constexpr double RIGIDITY_SCALE_FACTOR = 0.2;  ///< Facteur de scaling pour rigidity visuelle
};

} // namespace PhenoLab
