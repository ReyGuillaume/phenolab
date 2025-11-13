#ifndef PHENOLAB_GENE_H
#define PHENOLAB_GENE_H

#include <random>
#include <algorithm>

namespace phenolab {

/**
 * @brief Gène abstrait représentant un paramètre génomique avec mutation contrôlée
 */
struct Gene {
    float value = 0.0f;       // Valeur actuelle du gène
    float mutability = 0.05f; // Amplitude locale de mutation
    float frequency = 0.01f;  // Probabilité de mutation par génération
    float minValue = 0.0f;    // Valeur minimale autorisée
    float maxValue = 1.0f;    // Valeur maximale autorisée

    /**
     * @brief Constructeur par défaut
     */
    Gene() = default;

    /**
     * @brief Constructeur avec paramètres
     */
    Gene(float val, float mut, float freq, float minVal, float maxVal)
        : value(val), mutability(mut), frequency(freq), minValue(minVal), maxValue(maxVal) {}

    /**
     * @brief Mute le gène avec une probabilité et amplitude contrôlées
     * @param rng Générateur de nombres aléatoires
     */
    void mutate(std::mt19937 &rng);

    /**
     * @brief Clone le gène
     */
    Gene clone() const { return *this; }
};

} // namespace phenolab

#endif // PHENOLAB_GENE_H
