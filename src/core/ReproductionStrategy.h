// ReproductionStrategy.h - Phase 3.1 Advanced reproduction and crossover
#ifndef PHENOLAB_REPRODUCTION_STRATEGY_H
#define PHENOLAB_REPRODUCTION_STRATEGY_H

#include "core/Genome.h"
#include <random>

namespace phenolab {

/**
 * @brief Énumération des modes de crossover
 */
enum class CrossoverMode {
    Uniform,     // Crossover uniforme : chaque gène pris aléatoirement d'un parent
    BlockWise,   // Crossover par blocs : blocs entiers d'un parent
    SinglePoint, // Crossover à point unique : couper à un point
    TwoPoint     // Crossover à deux points : segment du milieu
};

/**
 * @brief Structure des paramètres de reproduction
 */
struct ReproductionParams {
    CrossoverMode crossoverMode = CrossoverMode::Uniform;
    float crossoverRate = 0.5f;        // Probabilité de prendre du parent1 vs parent2
    float mutationRate = 0.1f;         // Taux de mutation après crossover
    float mutationAmplitude = 0.05f;   // Amplitude des mutations
    bool preserveBlocks = true;        // Si true, respecter les blocs lors du crossover uniforme
    
    ReproductionParams() = default;
};

/**
 * @brief Classe pour gérer les stratégies de reproduction
 */
class ReproductionStrategy {
public:
    /**
     * @brief Constructeur avec paramètres
     */
    ReproductionStrategy(const ReproductionParams &params = ReproductionParams());
    
    /**
     * @brief Reproduit deux génomes pour créer un enfant
     * 
     * @param parent1 Premier parent
     * @param parent2 Second parent
     * @param rng Générateur aléatoire
     * @return Génome enfant
     */
    Genome reproduce(const Genome &parent1, const Genome &parent2, std::mt19937 &rng) const;
    
    /**
     * @brief Crossover uniforme : chaque gène choisi aléatoirement
     * 
     * @param parent1 Premier parent
     * @param parent2 Second parent
     * @param rng Générateur aléatoire
     * @return Génome résultant
     */
    Genome uniformCrossover(const Genome &parent1, const Genome &parent2, std::mt19937 &rng) const;
    
    /**
     * @brief Crossover par blocs : blocs entiers hérités d'un parent
     * 
     * @param parent1 Premier parent
     * @param parent2 Second parent
     * @param rng Générateur aléatoire
     * @return Génome résultant
     */
    Genome blockWiseCrossover(const Genome &parent1, const Genome &parent2, std::mt19937 &rng) const;
    
    /**
     * @brief Crossover à point unique
     * 
     * @param parent1 Premier parent
     * @param parent2 Second parent
     * @param rng Générateur aléatoire
     * @return Génome résultant
     */
    Genome singlePointCrossover(const Genome &parent1, const Genome &parent2, std::mt19937 &rng) const;
    
    /**
     * @brief Crossover à deux points
     * 
     * @param parent1 Premier parent
     * @param parent2 Second parent
     * @param rng Générateur aléatoire
     * @return Génome résultant
     */
    Genome twoPointCrossover(const Genome &parent1, const Genome &parent2, std::mt19937 &rng) const;
    
    /**
     * @brief Modifie les paramètres de reproduction
     */
    void setParams(const ReproductionParams &params) { params_ = params; }
    
    /**
     * @brief Récupère les paramètres actuels
     */
    const ReproductionParams& getParams() const { return params_; }

private:
    ReproductionParams params_;
    
    /**
     * @brief Applique la mutation sur un génome
     */
    void applyMutation(Genome &genome, std::mt19937 &rng) const;
};

} // namespace phenolab

#endif // PHENOLAB_REPRODUCTION_STRATEGY_H
