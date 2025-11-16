/*
 @licstart  The following is the entire license notice for the JavaScript code in this file.

 The MIT License (MIT)

 Copyright (C) 1997-2020 by Dimitri van Heesch

 Permission is hereby granted, free of charge, to any person obtaining a copy of this software
 and associated documentation files (the "Software"), to deal in the Software without restriction,
 including without limitation the rights to use, copy, modify, merge, publish, distribute,
 sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all copies or
 substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING
 BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

 @licend  The above is the entire license notice for the JavaScript code in this file
*/
var NAVTREE =
[
  [ "My Project", "index.html", [
    [ "PhenoLab — Système Evo-Devo", "md__e_v_o-_d_e_v_o.html", [
      [ "1. Introduction", "md__e_v_o-_d_e_v_o.html#autotoc_md1", null ],
      [ "2. Concepts clés", "md__e_v_o-_d_e_v_o.html#autotoc_md3", [
        [ "2.1 Génome Evo-Devo (<span class=\"tt\">GenomeEvo</span>)", "md__e_v_o-_d_e_v_o.html#autotoc_md4", null ],
        [ "2.2 Embryon (<span class=\"tt\">Embryo</span>)", "md__e_v_o-_d_e_v_o.html#autotoc_md6", null ],
        [ "2.3 Morphogènes", "md__e_v_o-_d_e_v_o.html#autotoc_md8", null ],
        [ "2.4 Développeur Evo-Devo (<span class=\"tt\">DeveloperEvo</span>)", "md__e_v_o-_d_e_v_o.html#autotoc_md10", null ]
      ] ],
      [ "3. Algorithmes clés", "md__e_v_o-_d_e_v_o.html#autotoc_md12", [
        [ "3.1 Diffusion de morphogènes", "md__e_v_o-_d_e_v_o.html#autotoc_md13", null ],
        [ "3.2 Division et différenciation des cellules", "md__e_v_o-_d_e_v_o.html#autotoc_md15", null ],
        [ "3.3 Génération de la géométrie 3D", "md__e_v_o-_d_e_v_o.html#autotoc_md17", null ]
      ] ],
      [ "4. Pipeline global", "md__e_v_o-_d_e_v_o.html#autotoc_md19", null ],
      [ "5. Avantages du système Evo-Devo", "md__e_v_o-_d_e_v_o.html#autotoc_md21", null ]
    ] ],
    [ "<b>Genome V7 – Système Générique et Évolutif (Détaillé)</b>", "md__g_e_n_o_m_e.html", [
      [ "<b>Détails conceptuels</b>", "md__g_e_n_o_m_e.html#autotoc_md24", [
        [ "<b>1. Spines</b>", "md__g_e_n_o_m_e.html#autotoc_md25", null ],
        [ "<b>2. Attachments</b>", "md__g_e_n_o_m_e.html#autotoc_md26", null ],
        [ "<b>3. Organizers</b>", "md__g_e_n_o_m_e.html#autotoc_md27", null ],
        [ "<b>4. PhysicalConstraints</b>", "md__g_e_n_o_m_e.html#autotoc_md28", null ],
        [ "<b>5. Appearance</b>", "md__g_e_n_o_m_e.html#autotoc_md29", null ],
        [ "<b>6. Evolution et Mutation</b>", "md__g_e_n_o_m_e.html#autotoc_md30", null ],
        [ "<b>7. MultiScale</b>", "md__g_e_n_o_m_e.html#autotoc_md31", null ]
      ] ],
      [ "<b>Pourquoi ce système peut générer toutes vos formes</b>", "md__g_e_n_o_m_e.html#autotoc_md33", null ]
    ] ],
    [ "GenomeEvo JSON Specification", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html", [
      [ "Overview", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md37", [
        [ "Key Concepts", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md38", null ]
      ] ],
      [ "JSON Schema", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md40", [
        [ "Root Object", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md41", null ]
      ] ],
      [ "Field Specifications", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md43", [
        [ "1. <span class=\"tt\">meta</span> - Metadata", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md44", null ],
        [ "2. <span class=\"tt\">axes</span> - Body Axes", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md46", [
          [ "AP (Anterior-Posterior) Axis", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md47", null ],
          [ "DV (Dorsal-Ventral) Axis", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md48", null ],
          [ "LR (Left-Right) Axis", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md49", null ]
        ] ],
        [ "3. <span class=\"tt\">morphogens</span> - Morphogen Definitions", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md51", null ],
        [ "4. <span class=\"tt\">organizers</span> - Morphogen Sources and Sinks", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md53", null ],
        [ "5. <span class=\"tt\">cellRules</span> - Cell Behavior Rules", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md55", [
          [ "5.1 <span class=\"tt\">proliferation</span> - Cell Division Rules", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md56", null ],
          [ "5.2 <span class=\"tt\">differentiation</span> - Cell Type Change Rules", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md58", null ],
          [ "5.3 <span class=\"tt\">polarity</span> - Oriented Growth Rules", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md60", null ]
        ] ],
        [ "6. <span class=\"tt\">mechanics</span> - Physical Simulation", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md62", null ],
        [ "7. <span class=\"tt\">render</span> - Visualization Parameters", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md64", null ],
        [ "8. <span class=\"tt\">development</span> - Simulation Control (Optional)", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md66", null ]
      ] ],
      [ "Validation Rules Summary", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md68", [
        [ "Critical Errors (prevent loading)", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md69", null ],
        [ "Warnings (allow loading with defaults)", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md70", null ],
        [ "Information", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md71", null ]
      ] ],
      [ "Complete Example", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md73", null ],
      [ "Implementation Notes", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md75", [
        [ "Parsing Order", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md76", null ],
        [ "Error Handling", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md77", null ],
        [ "Performance Considerations", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md78", null ]
      ] ],
      [ "Version History", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md80", null ],
      [ "References", "md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md82", null ]
    ] ],
    [ "🧪 PhenoLab", "md__r_e_a_d_m_e.html", [
      [ "Objectif", "md__r_e_a_d_m_e.html#autotoc_md85", null ],
      [ "Fonctionnalités", "md__r_e_a_d_m_e.html#autotoc_md87", null ],
      [ "Structure du génome", "md__r_e_a_d_m_e.html#autotoc_md89", null ],
      [ "Technologie", "md__r_e_a_d_m_e.html#autotoc_md91", null ],
      [ "Organisation du projet", "md__r_e_a_d_m_e.html#autotoc_md93", null ],
      [ "Usage", "md__r_e_a_d_m_e.html#autotoc_md95", null ],
      [ "Objectifs expérimentaux", "md__r_e_a_d_m_e.html#autotoc_md97", null ],
      [ "Pipeline", "md__r_e_a_d_m_e.html#autotoc_md99", null ],
      [ "Contributeurs", "md__r_e_a_d_m_e.html#autotoc_md100", null ]
    ] ],
    [ "PhenoLab — Roadmap Evo-Devo", "md__t_o_d_o.html", [
      [ "Phase 1 : Nettoyage et préparation de l'infrastructure", "md__t_o_d_o.html#autotoc_md103", [
        [ "1.1 Audit et suppression de l'ancien système", "md__t_o_d_o.html#autotoc_md104", null ],
        [ "1.2 Préparation de l'arborescence", "md__t_o_d_o.html#autotoc_md105", null ],
        [ "1.3 Documentation et exemples", "md__t_o_d_o.html#autotoc_md106", null ]
      ] ],
      [ "Phase 2 : Refondation du core Evo-Devo", "md__t_o_d_o.html#autotoc_md108", [
        [ "2.1 Nouveau modèle génomique Evo-Devo", "md__t_o_d_o.html#autotoc_md109", null ],
        [ "2.2 Développement embryonnaire : structures biologiques", "md__t_o_d_o.html#autotoc_md110", null ],
        [ "2.3 Moteur de développement : DeveloperEvo", "md__t_o_d_o.html#autotoc_md111", null ],
        [ "2.4 Conversion Embryon → Phenotype", "md__t_o_d_o.html#autotoc_md112", null ]
      ] ],
      [ "Phase 3 : Adaptation de l'UI et pipeline", "md__t_o_d_o.html#autotoc_md115", [
        [ "3.1 Éditeur JSON Evo-Devo", "md__t_o_d_o.html#autotoc_md116", null ],
        [ "3.2 Intégration viewport 3D", "md__t_o_d_o.html#autotoc_md117", null ],
        [ "3.3 Pipeline interactif UI", "md__t_o_d_o.html#autotoc_md118", null ]
      ] ],
      [ "Phase 4 : Fonctionnalités avancées et optimisations", "md__t_o_d_o.html#autotoc_md121", [
        [ "4.1 Système d'évolution", "md__t_o_d_o.html#autotoc_md122", null ],
        [ "4.2 Optimisations de performance", "md__t_o_d_o.html#autotoc_md123", null ],
        [ "4.3 Export et persistance", "md__t_o_d_o.html#autotoc_md124", null ],
        [ "4.4 Visualisation scientifique", "md__t_o_d_o.html#autotoc_md125", null ]
      ] ],
      [ "Phase 5 : Tests, documentation et polish", "md__t_o_d_o.html#autotoc_md127", [
        [ "5.1 Tests unitaires complets", "md__t_o_d_o.html#autotoc_md128", null ],
        [ "5.2 Tests d'intégration", "md__t_o_d_o.html#autotoc_md129", null ],
        [ "5.3 Documentation", "md__t_o_d_o.html#autotoc_md130", null ],
        [ "5.4 Polish et UX", "md__t_o_d_o.html#autotoc_md131", null ],
        [ "5.5 CI/CD et release", "md__t_o_d_o.html#autotoc_md132", null ]
      ] ],
      [ "Phase 6 : Extensions futures (optionnel)", "md__t_o_d_o.html#autotoc_md134", [
        [ "6.1 Environnement et interactions", "md__t_o_d_o.html#autotoc_md135", null ],
        [ "6.2 Génétique avancée", "md__t_o_d_o.html#autotoc_md136", null ],
        [ "6.3 Export vers moteurs externes", "md__t_o_d_o.html#autotoc_md137", null ]
      ] ]
    ] ]
  ] ]
];

var NAVTREEINDEX =
[
"index.html"
];

var SYNCONMSG = 'click to disable panel synchronization';
var SYNCOFFMSG = 'click to enable panel synchronization';
var LISTOFALLMEMBERS = 'List of all members';