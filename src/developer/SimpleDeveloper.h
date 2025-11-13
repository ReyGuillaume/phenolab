#ifndef PHENOLAB_SIMPLEDEVELOPER_H
#define PHENOLAB_SIMPLEDEVELOPER_H

#include "developer/Developer.h"

namespace phenolab {

/**
 * @brief Implémentation simple d'un developer procédural
 * Génère une structure arborescente basée sur les gènes du génome
 */
class SimpleDeveloper : public Developer {
public:
    /**
     * @brief Développe un génome en phénotype avec une croissance arborescente simple
     * @param genome Le génome à développer
     * @param rng Générateur de nombres aléatoires
     * @return Le phénotype généré
     */
    Phenotype develop(const Genome &genome, std::mt19937 &rng) const override;
    
private:
    /**
     * @brief Génère récursivement des branches
     * @param phenotype Phénotype en construction
     * @param parentIdx Index du nœud parent
     * @param position Position actuelle
     * @param direction Direction de croissance
     * @param depth Profondeur actuelle dans l'arbre
     * @param maxDepth Profondeur maximale
     * @param genome Génome pour paramètres
     * @param rng Générateur RNG
     */
    void growBranch(Phenotype &phenotype, int parentIdx, 
                   float position[3], float direction[3],
                   int depth, int maxDepth,
                   const Genome &genome, std::mt19937 &rng) const;
    
    /**
     * @brief Extrait un paramètre du génome avec valeur par défaut
     */
    float getGeneValue(const Genome &genome, const std::string &name, float defaultValue) const;
};

} // namespace phenolab

#endif // PHENOLAB_SIMPLEDEVELOPER_H
