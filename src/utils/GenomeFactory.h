// GenomeFactory.h - Factory pour créer des génomes prédéfinis
#ifndef PHENOLAB_GENOMEFACTORY_H
#define PHENOLAB_GENOMEFACTORY_H

#include "core/Genome.h"

namespace phenolab {

/**
 * @brief Factory pour créer des génomes prédéfinis selon GENOME.md
 */
class GenomeFactory {
public:
    /**
     * @brief Crée un génome de type Laminaire (algue)
     */
    static Genome createLaminariaGenome();

    /**
     * @brief Crée un génome de type Méduse
     */
    static Genome createJellyfishGenome();

    /**
     * @brief Crée un génome minimal pour tests
     */
    static Genome createMinimalGenome();
};

} // namespace phenolab

#endif // PHENOLAB_GENOMEFACTORY_H
