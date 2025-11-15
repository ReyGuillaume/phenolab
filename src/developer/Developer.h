/**
 * @file Developer.h
 * @brief Interface abstraite pour génération de phénotypes (Phase 4.1)
 */

#pragma once

#include "core/Genome.h"
#include "core/Phenotype.h"

namespace PhenoLab {

/**
 * @brief Classe abstraite pour développer un Genome en Phenotype
 * 
 * Les implémentations concrètes définissent comment interpréter
 * le genome pour générer la géométrie 3D.
 */
class Developer {
public:
    virtual ~Developer() = default;
    
    /**
     * @brief Génère un phénotype à partir d'un genome
     * @param genome Le genome source
     * @return Phenotype contenant la géométrie générée
     */
    virtual Phenotype develop(const Genome& genome) = 0;
};

} // namespace PhenoLab
