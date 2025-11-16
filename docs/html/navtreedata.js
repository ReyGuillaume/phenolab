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
  [ "VotreProjet", "index.html", [
    [ "PhenoLab — Système Evo-Devo", "d8/d41/md__e_v_o-_d_e_v_o.html", [
      [ "1. Introduction", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md30", null ],
      [ "2. Concepts clés", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md32", [
        [ "2.1 Génome Evo-Devo (<span class=\"tt\">GenomeEvo</span>)", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md33", null ],
        [ "2.2 Embryon (<span class=\"tt\">Embryo</span>)", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md35", null ],
        [ "2.3 Morphogènes", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md37", null ],
        [ "2.4 Développeur Evo-Devo (<span class=\"tt\">DeveloperEvo</span>)", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md39", null ]
      ] ],
      [ "3. Algorithmes clés", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md41", [
        [ "3.1 Diffusion de morphogènes", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md42", null ],
        [ "3.2 Division et différenciation des cellules", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md44", null ],
        [ "3.3 Génération de la géométrie 3D", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md46", null ]
      ] ],
      [ "4. Pipeline global", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md48", null ],
      [ "5. Avantages du système Evo-Devo", "d8/d41/md__e_v_o-_d_e_v_o.html#autotoc_md50", null ]
    ] ],
    [ "<b>Genome V7 – Système Générique et Évolutif (Détaillé)</b>", "d9/db2/md__g_e_n_o_m_e.html", [
      [ "<b>Détails conceptuels</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md53", [
        [ "<b>1. Spines</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md54", null ],
        [ "<b>2. Attachments</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md55", null ],
        [ "<b>3. Organizers</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md56", null ],
        [ "<b>4. PhysicalConstraints</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md57", null ],
        [ "<b>5. Appearance</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md58", null ],
        [ "<b>6. Evolution et Mutation</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md59", null ],
        [ "<b>7. MultiScale</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md60", null ]
      ] ],
      [ "<b>Pourquoi ce système peut générer toutes vos formes</b>", "d9/db2/md__g_e_n_o_m_e.html#autotoc_md62", null ]
    ] ],
    [ "GenomeEvo JSON Specification", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html", [
      [ "Overview", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md66", [
        [ "Key Concepts", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md67", null ]
      ] ],
      [ "JSON Schema", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md69", [
        [ "Root Object", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md70", null ]
      ] ],
      [ "Field Specifications", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md72", [
        [ "1. <span class=\"tt\">meta</span> - Metadata", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md73", null ],
        [ "2. <span class=\"tt\">axes</span> - Body Axes", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md75", [
          [ "AP (Anterior-Posterior) Axis", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md76", null ],
          [ "DV (Dorsal-Ventral) Axis", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md77", null ],
          [ "LR (Left-Right) Axis", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md78", null ]
        ] ],
        [ "3. <span class=\"tt\">morphogens</span> - Morphogen Definitions", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md80", null ],
        [ "4. <span class=\"tt\">organizers</span> - Morphogen Sources and Sinks", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md82", null ],
        [ "5. <span class=\"tt\">cellRules</span> - Cell Behavior Rules", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md84", [
          [ "5.1 <span class=\"tt\">proliferation</span> - Cell Division Rules", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md85", null ],
          [ "5.2 <span class=\"tt\">differentiation</span> - Cell Type Change Rules", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md87", null ],
          [ "5.3 <span class=\"tt\">polarity</span> - Oriented Growth Rules", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md89", null ]
        ] ],
        [ "6. <span class=\"tt\">mechanics</span> - Physical Simulation", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md91", null ],
        [ "7. <span class=\"tt\">render</span> - Visualization Parameters", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md93", null ],
        [ "8. <span class=\"tt\">development</span> - Simulation Control (Optional)", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md95", null ]
      ] ],
      [ "Validation Rules Summary", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md97", [
        [ "Critical Errors (prevent loading)", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md98", null ],
        [ "Warnings (allow loading with defaults)", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md99", null ],
        [ "Information", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md100", null ]
      ] ],
      [ "Complete Example", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md102", null ],
      [ "Implementation Notes", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md104", [
        [ "Parsing Order", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md105", null ],
        [ "Error Handling", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md106", null ],
        [ "Performance Considerations", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md107", null ]
      ] ],
      [ "Version History", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md109", null ],
      [ "References", "de/d3c/md__g_e_n_o_m_e___e_v_o___s_p_e_c.html#autotoc_md111", null ]
    ] ],
    [ "🧪 PhenoLab", "d3/dcc/md__r_e_a_d_m_e.html", [
      [ "Objectif", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md114", null ],
      [ "Fonctionnalités", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md116", null ],
      [ "Structure du génome", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md118", null ],
      [ "Technologie", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md120", null ],
      [ "Organisation du projet", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md122", null ],
      [ "Usage", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md124", null ],
      [ "Objectifs expérimentaux", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md126", null ],
      [ "Pipeline", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md128", null ],
      [ "Contributeurs", "d3/dcc/md__r_e_a_d_m_e.html#autotoc_md129", null ]
    ] ],
    [ "PhenoLab — Roadmap Evo-Devo", "df/d5a/md__t_o_d_o.html", [
      [ "Phase 1 : Nettoyage et préparation de l'infrastructure", "df/d5a/md__t_o_d_o.html#autotoc_md147", [
        [ "1.1 Audit et suppression de l'ancien système", "df/d5a/md__t_o_d_o.html#autotoc_md148", null ],
        [ "1.2 Préparation de l'arborescence", "df/d5a/md__t_o_d_o.html#autotoc_md149", null ],
        [ "1.3 Documentation et exemples", "df/d5a/md__t_o_d_o.html#autotoc_md150", null ]
      ] ],
      [ "Phase 2 : Refondation du core Evo-Devo", "df/d5a/md__t_o_d_o.html#autotoc_md152", [
        [ "2.1 Nouveau modèle génomique Evo-Devo", "df/d5a/md__t_o_d_o.html#autotoc_md153", null ],
        [ "2.2 Développement embryonnaire : structures biologiques", "df/d5a/md__t_o_d_o.html#autotoc_md154", null ],
        [ "2.3 Moteur de développement : DeveloperEvo", "df/d5a/md__t_o_d_o.html#autotoc_md155", null ],
        [ "2.4 Conversion Embryon → Phenotype", "df/d5a/md__t_o_d_o.html#autotoc_md156", null ]
      ] ],
      [ "Phase 3 : Adaptation de l'UI et pipeline", "df/d5a/md__t_o_d_o.html#autotoc_md159", [
        [ "3.1 Éditeur JSON Evo-Devo", "df/d5a/md__t_o_d_o.html#autotoc_md160", null ],
        [ "3.2 Intégration viewport 3D", "df/d5a/md__t_o_d_o.html#autotoc_md161", null ],
        [ "3.3 Pipeline interactif UI", "df/d5a/md__t_o_d_o.html#autotoc_md162", null ]
      ] ],
      [ "Phase 4 : Fonctionnalités avancées et optimisations", "df/d5a/md__t_o_d_o.html#autotoc_md165", [
        [ "4.1 Système d'évolution", "df/d5a/md__t_o_d_o.html#autotoc_md166", null ],
        [ "4.2 Optimisations de performance", "df/d5a/md__t_o_d_o.html#autotoc_md167", null ],
        [ "4.3 Export et persistance", "df/d5a/md__t_o_d_o.html#autotoc_md168", null ],
        [ "4.4 Visualisation scientifique", "df/d5a/md__t_o_d_o.html#autotoc_md169", null ]
      ] ],
      [ "Phase 5 : Tests, documentation et polish", "df/d5a/md__t_o_d_o.html#autotoc_md171", [
        [ "5.1 Tests unitaires complets", "df/d5a/md__t_o_d_o.html#autotoc_md172", null ],
        [ "5.2 Tests d'intégration", "df/d5a/md__t_o_d_o.html#autotoc_md173", null ],
        [ "5.3 Documentation", "df/d5a/md__t_o_d_o.html#autotoc_md174", null ],
        [ "5.4 Polish et UX", "df/d5a/md__t_o_d_o.html#autotoc_md175", null ],
        [ "5.5 CI/CD et release", "df/d5a/md__t_o_d_o.html#autotoc_md176", null ]
      ] ],
      [ "Phase 6 : Extensions futures (optionnel)", "df/d5a/md__t_o_d_o.html#autotoc_md178", [
        [ "6.1 Environnement et interactions", "df/d5a/md__t_o_d_o.html#autotoc_md179", null ],
        [ "6.2 Génétique avancée", "df/d5a/md__t_o_d_o.html#autotoc_md180", null ],
        [ "6.3 Export vers moteurs externes", "df/d5a/md__t_o_d_o.html#autotoc_md181", null ]
      ] ]
    ] ],
    [ "Test List", "d4/df6/test.html", null ],
    [ "Namespaces", "namespaces.html", [
      [ "Namespace List", "namespaces.html", "namespaces_dup" ],
      [ "Namespace Members", "namespacemembers.html", [
        [ "All", "namespacemembers.html", null ],
        [ "Typedefs", "namespacemembers_type.html", null ],
        [ "Enumerations", "namespacemembers_enum.html", null ]
      ] ]
    ] ],
    [ "Classes", "annotated.html", [
      [ "Class List", "annotated.html", "annotated_dup" ],
      [ "Class Index", "classes.html", null ],
      [ "Class Hierarchy", "hierarchy.html", "hierarchy" ],
      [ "Class Members", "functions.html", [
        [ "All", "functions.html", "functions_dup" ],
        [ "Functions", "functions_func.html", "functions_func" ],
        [ "Variables", "functions_vars.html", "functions_vars" ],
        [ "Typedefs", "functions_type.html", null ],
        [ "Enumerations", "functions_enum.html", null ]
      ] ]
    ] ],
    [ "Files", "files.html", [
      [ "File List", "files.html", "files_dup" ],
      [ "File Members", "globals.html", [
        [ "All", "globals.html", "globals_dup" ],
        [ "Functions", "globals_func.html", "globals_func" ],
        [ "Typedefs", "globals_type.html", null ],
        [ "Macros", "globals_defs.html", null ]
      ] ]
    ] ]
  ] ]
];

var NAVTREEINDEX =
[
"annotated.html",
"d2/d1f/structphenolab_1_1_development_result.html#aab675dcaa516c1e563f1fe10c68903dc",
"d4/d22/class_pheno_lab_1_1_simulation_controller.html#a576904682125ee84ee886ca86d47f827",
"d5/dda/classphenolab_1_1_embryo.html#a0b257ab451f849a0722d3637952d7202",
"d6/daf/class_pheno_lab_1_1_viewport3_d.html#a832aec5a38092f806da525ff5eb58a6c",
"d8/d55/structphenolab_1_1_color.html#a3f881a5460a8a2bd170a9d875ff0f65e",
"da/dab/class_pheno_lab_1_1_editor_panel.html#a92e6fa80b96b72b4888104aaf40c97a4",
"dc/d31/classphenolab_1_1_shader.html#ac00478e37e56b837fc909d19a62fd1c1",
"de/d32/classphenolab_1_1_input_manager.html#a3d720fc40aaf162a5d97c1fb93c80fc3",
"dir_da5c6b39c0a2f54e57df6799511cd3ab.html"
];

var SYNCONMSG = 'click to disable panel synchronization';
var SYNCOFFMSG = 'click to enable panel synchronization';
var LISTOFALLMEMBERS = 'List of all members';