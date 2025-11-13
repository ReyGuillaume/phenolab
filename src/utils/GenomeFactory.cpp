// GenomeFactory.cpp - Implémentation des génomes prédéfinis
#include "utils/GenomeFactory.h"

namespace phenolab {

Genome GenomeFactory::createLaminariaGenome() {
    Genome g;

    // --- Gènes fondamentaux (conformes à GENOME.md) ---
    g.addGene("growth_bias", Gene(0.8f, 0.05f, 0.02f, 0.0f, 1.0f));
    g.addGene("branching_intensity", Gene(0.1f, 0.03f, 0.02f, 0.0f, 1.0f));
    g.addGene("branching_angle_mean", Gene(0.2f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("curvature_bias", Gene(0.1f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("symmetry_factor", Gene(0.9f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("anisotropy_factor", Gene(0.7f, 0.05f, 0.01f, 0.0f, 1.0f));

    g.addGene("base_size", Gene(0.15f, 0.02f, 0.01f, 0.05f, 0.3f));
    g.addGene("length_width_ratio", Gene(5.0f, 0.2f, 0.01f, 1.0f, 10.0f));
    g.addGene("tapering", Gene(0.4f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("curvature_local", Gene(0.05f, 0.02f, 0.01f, 0.0f, 0.5f));
    g.addGene("roughness", Gene(0.1f, 0.03f, 0.01f, 0.0f, 0.5f));
    g.addGene("connectivity_strength", Gene(0.8f, 0.05f, 0.01f, 0.0f, 1.0f));

    g.addGene("pigment_red", Gene(0.2f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("pigment_green", Gene(0.8f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("pigment_blue", Gene(0.2f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("opacity", Gene(1.0f, 0.01f, 0.01f, 0.5f, 1.0f));
    g.addGene("specularity", Gene(0.1f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("texture_scale", Gene(0.3f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("luminescence_factor", Gene(0.0f, 0.01f, 0.01f, 0.0f, 1.0f));

    g.addGene("elasticity", Gene(0.6f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("growth_rate", Gene(0.08f, 0.02f, 0.01f, 0.01f, 1.0f));
    g.addGene("energy_efficiency", Gene(0.7f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("recovery_factor", Gene(0.5f, 0.05f, 0.01f, 0.0f, 1.0f));

    // --- Définition des blocs corrélés ---
    // Bloc 1 : forme globale
    GeneBlock block1;
    block1.block_mutability = 0.02f;
    block1.addGene(&g.getGene("growth_bias"));
    block1.addGene(&g.getGene("symmetry_factor"));
    block1.addGene(&g.getGene("anisotropy_factor"));
    g.geneBlocks.push_back(block1);

    // Bloc 2 : branching et ondulations
    GeneBlock block2;
    block2.block_mutability = 0.03f;
    block2.addGene(&g.getGene("branching_intensity"));
    block2.addGene(&g.getGene("branching_angle_mean"));
    block2.addGene(&g.getGene("curvature_bias"));
    g.geneBlocks.push_back(block2);

    // Bloc 3 : dimensions locales
    GeneBlock block3;
    block3.block_mutability = 0.05f;
    block3.addGene(&g.getGene("base_size"));
    block3.addGene(&g.getGene("length_width_ratio"));
    block3.addGene(&g.getGene("tapering"));
    block3.addGene(&g.getGene("curvature_local"));
    g.geneBlocks.push_back(block3);

    // Bloc 4 : matériaux et couleurs
    GeneBlock block4;
    block4.block_mutability = 0.08f;
    block4.addGene(&g.getGene("pigment_red"));
    block4.addGene(&g.getGene("pigment_green"));
    block4.addGene(&g.getGene("pigment_blue"));
    block4.addGene(&g.getGene("opacity"));
    block4.addGene(&g.getGene("specularity"));
    block4.addGene(&g.getGene("texture_scale"));
    g.geneBlocks.push_back(block4);

    // Bloc 5 : dynamique et flexibilité
    GeneBlock block5;
    block5.block_mutability = 0.05f;
    block5.addGene(&g.getGene("elasticity"));
    block5.addGene(&g.getGene("growth_rate"));
    block5.addGene(&g.getGene("energy_efficiency"));
    block5.addGene(&g.getGene("recovery_factor"));
    g.geneBlocks.push_back(block5);

    return g;
}

Genome GenomeFactory::createJellyfishGenome() {
    Genome g;

    // --- Gènes fondamentaux (conformes à GENOME.md) ---
    g.addGene("growth_bias", Gene(0.7f, 0.05f, 0.02f, 0.0f, 1.0f));
    g.addGene("branching_intensity", Gene(0.4f, 0.05f, 0.02f, 0.0f, 1.0f));
    g.addGene("branching_angle_mean", Gene(0.8f, 0.1f, 0.02f, 0.0f, 1.0f));
    g.addGene("curvature_bias", Gene(0.3f, 0.05f, 0.02f, 0.0f, 1.0f));
    g.addGene("symmetry_factor", Gene(0.95f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("anisotropy_factor", Gene(0.4f, 0.05f, 0.01f, 0.0f, 1.0f));

    g.addGene("base_size", Gene(0.08f, 0.02f, 0.01f, 0.02f, 0.2f));
    g.addGene("length_width_ratio", Gene(1.5f, 0.1f, 0.01f, 0.5f, 5.0f));
    g.addGene("tapering", Gene(0.5f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("curvature_local", Gene(0.2f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("roughness", Gene(0.05f, 0.02f, 0.01f, 0.0f, 0.3f));
    g.addGene("connectivity_strength", Gene(0.6f, 0.05f, 0.01f, 0.0f, 1.0f));

    g.addGene("pigment_red", Gene(0.4f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("pigment_green", Gene(0.6f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("pigment_blue", Gene(0.9f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("opacity", Gene(0.4f, 0.02f, 0.01f, 0.1f, 1.0f));
    g.addGene("specularity", Gene(0.3f, 0.02f, 0.01f, 0.0f, 1.0f));
    g.addGene("texture_scale", Gene(0.2f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("luminescence_factor", Gene(0.1f, 0.02f, 0.01f, 0.0f, 1.0f));

    g.addGene("elasticity", Gene(0.9f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("growth_rate", Gene(0.05f, 0.02f, 0.01f, 0.01f, 1.0f));
    g.addGene("energy_efficiency", Gene(0.7f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("recovery_factor", Gene(0.8f, 0.05f, 0.01f, 0.0f, 1.0f));

    // --- Blocs corrélés (même structure que Laminaria) ---
    GeneBlock block1;
    block1.block_mutability = 0.02f;
    block1.addGene(&g.getGene("growth_bias"));
    block1.addGene(&g.getGene("symmetry_factor"));
    block1.addGene(&g.getGene("anisotropy_factor"));
    g.geneBlocks.push_back(block1);

    GeneBlock block2;
    block2.block_mutability = 0.03f;
    block2.addGene(&g.getGene("branching_intensity"));
    block2.addGene(&g.getGene("branching_angle_mean"));
    block2.addGene(&g.getGene("curvature_bias"));
    g.geneBlocks.push_back(block2);

    GeneBlock block3;
    block3.block_mutability = 0.05f;
    block3.addGene(&g.getGene("base_size"));
    block3.addGene(&g.getGene("length_width_ratio"));
    block3.addGene(&g.getGene("tapering"));
    block3.addGene(&g.getGene("curvature_local"));
    g.geneBlocks.push_back(block3);

    GeneBlock block4;
    block4.block_mutability = 0.08f;
    block4.addGene(&g.getGene("pigment_red"));
    block4.addGene(&g.getGene("pigment_green"));
    block4.addGene(&g.getGene("pigment_blue"));
    block4.addGene(&g.getGene("opacity"));
    block4.addGene(&g.getGene("specularity"));
    block4.addGene(&g.getGene("texture_scale"));
    g.geneBlocks.push_back(block4);

    GeneBlock block5;
    block5.block_mutability = 0.05f;
    block5.addGene(&g.getGene("elasticity"));
    block5.addGene(&g.getGene("growth_rate"));
    block5.addGene(&g.getGene("energy_efficiency"));
    block5.addGene(&g.getGene("recovery_factor"));
    g.geneBlocks.push_back(block5);

    return g;
}

Genome GenomeFactory::createMinimalGenome() {
    Genome g;
    
    // Génome minimal pour tests rapides
    g.addGene("growth_bias", Gene(0.5f, 0.05f, 0.01f, 0.0f, 1.0f));
    g.addGene("symmetry_factor", Gene(0.8f, 0.05f, 0.01f, 0.0f, 1.0f));
    
    GeneBlock block;
    block.block_mutability = 0.05f;
    block.addGene(&g.getGene("growth_bias"));
    block.addGene(&g.getGene("symmetry_factor"));
    g.geneBlocks.push_back(block);
    
    return g;
}

} // namespace phenolab
