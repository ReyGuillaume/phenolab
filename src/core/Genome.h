#ifndef PHENOLAB_GENOME_H
#define PHENOLAB_GENOME_H

#include "biology/Gene.h"
#include "biology/GeneBlock.h"
#include <unordered_map>
#include <vector>
#include <string>
#include <random>

namespace phenolab {

/**
 * @brief Génome complet contenant tous les gènes abstraits et blocs corrélés
 */
class Genome {
public:
    std::unordered_map<std::string, Gene> genes;  // Table des gènes neutres
    std::vector<GeneBlock> geneBlocks;           // Blocs corrélés pour mutations graduelles
    
    float mutationRate = 0.02f;                  // Facteur global de mutation
    float mutationAmplitude = 0.1f;              // Amplitude globale des mutations

    /**
     * @brief Constructeur par défaut
     */
    Genome();

    /**
     * @brief Mute tous les blocs de gènes pour créer un enfant
     * @param rng Générateur de nombres aléatoires
     */
    void mutateChild(std::mt19937 &rng);

    /**
     * @brief Crée un enfant par recombinaison avec un autre génome
     * @param other L'autre parent
     * @param rng Générateur de nombres aléatoires
     * @return Nouveau génome enfant
     */
    Genome crossover(const Genome &other, std::mt19937 &rng) const;

    /**
     * @brief Sérialise le génome en JSON
     * @return Chaîne JSON représentant le génome
     */
    std::string serialize() const;

    /**
     * @brief Désérialise un génome depuis JSON
     * @param jsonStr Chaîne JSON contenant le génome
     * @return true si succès, false sinon
     */
    bool deserialize(const std::string &jsonStr);

    /**
     * @brief Désérialise un génome depuis un format texte simple (key=value par ligne)
     * @param textStr Texte avec format key=value
     * @return true si succès, false sinon
     */
    bool deserializeText(const std::string &textStr);

    /**
     * @brief Valide que tous les gènes sont dans leurs limites
     */
    void validate();

    /**
     * @brief Ajoute un gène au génome
     * @param name Nom du gène
     * @param gene Gène à ajouter
     */
    void addGene(const std::string &name, const Gene &gene) {
        genes[name] = gene;
    }

    /**
     * @brief Récupère un gène par nom
     * @param name Nom du gène
     * @return Référence au gène (throw si non trouvé)
     */
    Gene& getGene(const std::string &name) {
        return genes.at(name);
    }

    /**
     * @brief Vérifie si un gène existe
     * @param name Nom du gène
     * @return true si le gène existe
     */
    bool hasGene(const std::string &name) const {
        return genes.count(name) > 0;
    }
};

} // namespace phenolab

#endif // PHENOLAB_GENOME_H
