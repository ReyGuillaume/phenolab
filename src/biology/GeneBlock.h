#ifndef PHENOLAB_GENEBLOCK_H
#define PHENOLAB_GENEBLOCK_H

#include "biology/Gene.h"
#include <vector>
#include <random>

namespace phenolab {

/**
 * @brief Bloc de gènes corrélés pour mutations coordonnées
 */
struct GeneBlock {
    std::vector<Gene*> genes;          // Pointeurs vers les gènes du bloc
    float block_mutability = 0.05f;    // Amplitude de mutation globale du bloc

    /**
     * @brief Constructeur par défaut
     */
    GeneBlock() = default;

    /**
     * @brief Mute tous les gènes du bloc avec une amplitude coordonnée
     * @param rng Générateur de nombres aléatoires
     */
    void mutate(std::mt19937 &rng);

    /**
     * @brief Ajoute un gène au bloc
     * @param gene Pointeur vers le gène à ajouter
     */
    void addGene(Gene* gene) {
        genes.push_back(gene);
    }
};

} // namespace phenolab

#endif // PHENOLAB_GENEBLOCK_H
