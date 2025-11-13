#ifndef PHENOLAB_DEVELOPER_H
#define PHENOLAB_DEVELOPER_H

#include "core/Genome.h"
#include "core/Phenotype.h"
#include <random>

namespace phenolab {

/**
 * @brief Interface abstraite pour les algorithmes de développement
 * Transforme un génome en phénotype 3D
 */
class Developer {
public:
    virtual ~Developer() = default;
    
    /**
     * @brief Développe un génome en phénotype
     * @param genome Le génome à développer
     * @param rng Générateur de nombres aléatoires pour la variation
     * @return Le phénotype généré
     */
    virtual Phenotype develop(const Genome &genome, std::mt19937 &rng) const = 0;
};

} // namespace phenolab

#endif // PHENOLAB_DEVELOPER_H
