// LSystemDeveloper.h - Phase 2.2 L-System based developer
#ifndef PHENOLAB_LSYSTEM_DEVELOPER_H
#define PHENOLAB_LSYSTEM_DEVELOPER_H

#include "developer/Developer.h"
#include <string>
#include <unordered_map>
#include <vector>

namespace phenolab {

/**
 * @brief Développeur basé sur un système de Lindenmayer (L-System)
 * 
 * Utilise des règles de production pour générer une chaîne de symboles,
 * puis interprète cette chaîne avec une turtle graphics pour créer le phénotype.
 * 
 * Symboles:
 * - F : avancer et créer un segment
 * - + : tourner à gauche
 * - - : tourner à droite
 * - [ : sauvegarder position/direction (push stack)
 * - ] : restaurer position/direction (pop stack)
 */
class LSystemDeveloper : public Developer {
public:
    /**
     * @brief Constructeur par défaut
     */
    LSystemDeveloper();
    
    /**
     * @brief Développe un génome en phénotype via L-System
     * @param genome Le génome source
     * @param rng Générateur de nombres aléatoires
     * @return Le phénotype généré
     */
    Phenotype develop(const Genome &genome, std::mt19937 &rng) const override;

private:
    /**
     * @brief Structure représentant l'état de la turtle
     */
    struct TurtleState {
        float position[3];
        float direction[3];
        float up[3];
        float scale;
        int nodeIndex;
    };
    
    /**
     * @brief Initialise les règles de production basées sur le génome
     * @param genome Le génome source
     * @param rules Map de règles (symbole -> chaîne de remplacement)
     */
    void initializeRules(const Genome &genome, 
                        std::unordered_map<char, std::string> &rules) const;
    
    /**
     * @brief Expande une chaîne L-System selon les règles
     * @param axiom Chaîne initiale
     * @param rules Règles de production
     * @param iterations Nombre d'itérations
     * @return Chaîne expansée
     */
    std::string expandLSystem(const std::string &axiom,
                              const std::unordered_map<char, std::string> &rules,
                              int iterations) const;
    
    /**
     * @brief Interprète une chaîne L-System pour créer le phénotype
     * @param lstring Chaîne L-System à interpréter
     * @param phenotype Phénotype à remplir
     * @param genome Génome pour les paramètres
     * @param rng Générateur aléatoire
     */
    void interpretLString(const std::string &lstring,
                         Phenotype &phenotype,
                         const Genome &genome,
                         std::mt19937 &rng) const;
    
    /**
     * @brief Rotation d'un vecteur autour d'un axe
     * @param vec Vecteur à tourner
     * @param axis Axe de rotation
     * @param angle Angle en radians
     */
    void rotateVector(float vec[3], const float axis[3], float angle) const;
    
    /**
     * @brief Récupère la valeur d'un gène avec valeur par défaut
     */
    float getGeneValue(const Genome &genome, const std::string &name, float defaultValue) const;
};

} // namespace phenolab

#endif // PHENOLAB_LSYSTEM_DEVELOPER_H
