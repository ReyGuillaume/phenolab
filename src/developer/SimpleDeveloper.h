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
};

} // namespace PhenoLab
