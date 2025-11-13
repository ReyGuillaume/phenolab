// MutationPolicy.h - Phase 3.2 Progressive mutations and amplitude control
#ifndef PHENOLAB_MUTATION_POLICY_H
#define PHENOLAB_MUTATION_POLICY_H

#include "core/Genome.h"
#include <random>
#include <vector>

namespace phenolab {

/**
 * @brief Énumération des politiques de mutation
 */
enum class MutationPolicyType {
    Local,    // Mutations locales : chaque gène mute indépendamment
    Block,    // Mutations par blocs : blocs entiers mutent ensemble
    Global    // Mutations globales : toutes coordonnées avec une amplitude commune
};

/**
 * @brief Paramètres de mutation
 */
struct MutationParams {
    MutationPolicyType policyType = MutationPolicyType::Local;
    float baseRate = 0.1f;              // Taux de mutation de base
    float baseAmplitude = 0.05f;        // Amplitude de base
    float adaptiveDecay = 0.95f;        // Décroissance adaptative de l'amplitude
    float minAmplitude = 0.001f;        // Amplitude minimale
    bool useAdaptive = false;           // Activer l'adaptation progressive
    
    MutationParams() = default;
};

/**
 * @brief Statistiques de mutation pour analyse de stabilité
 */
struct MutationStats {
    float meanChange = 0.0f;            // Changement moyen des valeurs
    float variance = 0.0f;              // Variance des changements
    float maxChange = 0.0f;             // Changement maximal observé
    int genesChanged = 0;               // Nombre de gènes ayant muté
    int totalGenes = 0;                 // Nombre total de gènes
    
    /**
     * @brief Calcule le ratio de gènes mutés
     */
    float getMutationRatio() const {
        return totalGenes > 0 ? static_cast<float>(genesChanged) / totalGenes : 0.0f;
    }
};

/**
 * @brief Classe pour gérer les politiques de mutation
 */
class MutationPolicy {
public:
    /**
     * @brief Constructeur avec paramètres
     */
    MutationPolicy(const MutationParams &params = MutationParams());
    
    /**
     * @brief Applique une mutation selon la politique définie
     * 
     * @param genome Génome à muter
     * @param rng Générateur aléatoire
     * @return Statistiques de la mutation
     */
    MutationStats applyMutation(Genome &genome, std::mt19937 &rng);
    
    /**
     * @brief Mutation locale : chaque gène indépendamment
     */
    MutationStats localMutation(Genome &genome, std::mt19937 &rng);
    
    /**
     * @brief Mutation par blocs : blocs coordonnés
     */
    MutationStats blockMutation(Genome &genome, std::mt19937 &rng);
    
    /**
     * @brief Mutation globale : amplitude commune
     */
    MutationStats globalMutation(Genome &genome, std::mt19937 &rng);
    
    /**
     * @brief Ajuste l'amplitude de mutation (pour adaptation progressive)
     */
    void adaptAmplitude();
    
    /**
     * @brief Réinitialise l'amplitude à la valeur de base
     */
    void resetAmplitude() { currentAmplitude_ = params_.baseAmplitude; }
    
    /**
     * @brief Récupère l'amplitude actuelle
     */
    float getCurrentAmplitude() const { return currentAmplitude_; }
    
    /**
     * @brief Modifie les paramètres
     */
    void setParams(const MutationParams &params) { params_ = params; }
    
    /**
     * @brief Récupère les paramètres
     */
    const MutationParams& getParams() const { return params_; }
    
    /**
     * @brief Calcule la distance entre deux génomes
     */
    static float genomicDistance(const Genome &genome1, const Genome &genome2);
    
    /**
     * @brief Mesure la stabilité sur plusieurs générations
     */
    static float measureStability(const std::vector<Genome> &generations);

private:
    MutationParams params_;
    float currentAmplitude_;
    
    /**
     * @brief Mute un gène individuel
     */
    bool mutateGene(Gene &gene, std::mt19937 &rng, float amplitude, float &changeAmount);
};

} // namespace phenolab

#endif // PHENOLAB_MUTATION_POLICY_H
