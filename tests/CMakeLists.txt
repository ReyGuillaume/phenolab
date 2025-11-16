cmake_minimum_required(VERSION 3.15)

# Test executable with Google Test
add_executable(phenolab-tests
    core/test_genome.cpp
    core/test_phenotype.cpp
    core/test_genome_structures.cpp
    core/test_genome_parser.cpp
    core/test_genome_validator.cpp
    core/test_genome_export.cpp
    evo/test_genomeevo_structures.cpp
    evo/test_genomeevo_validation.cpp
    evo/test_genomeevo_serialization.cpp
    evo/test_genomeevo_parser.cpp
    evo/test_developerevo_init.cpp
    evo/test_developerevo_simulation.cpp
    evo/test_developerevo_errors.cpp
    biology/test_cell.cpp
    biology/test_morphogen.cpp
    biology/test_embryo_init.cpp
    biology/test_embryo_step.cpp
    biology/test_spatial_queries.cpp
    biology/test_meshgenerator_simple.cpp
    biology/test_meshgenerator_complex.cpp
    biology/test_meshgenerator_colors.cpp
    biology/test_meshgenerator_normals.cpp
    biology/test_phenotype_integration.cpp
    renderer/test_glmesh.cpp
    renderer/test_meshbuilder.cpp
    renderer/test_shader.cpp
    renderer/test_orbitcamera.cpp
    renderer/test_inputmanager.cpp
    renderer/test_camera_imgui_integration.cpp
    renderer/test_mvp_matrices.cpp
    renderer/test_picking.cpp
    utils/test_build.cpp
    ui/test_window.cpp
    ui/test_editor_panel.cpp
    ui/test_editor_generation.cpp
    ui/test_editor_parsing.cpp
    ui/test_phenotype_generation.cpp
    ui/test_mesh_conversion.cpp
    ui/test_viewport3d.cpp
    ui/test_layout.cpp
    ui/test_editor_evo_loading.cpp
    ui/test_editor_evo_validation.cpp
    ui/test_editor_evo_buttons.cpp
)

target_link_libraries(phenolab-tests PRIVATE
    phenolab-core
    glfw
    imgui
    GTest::gtest_main
    ${OPENGL_LIBRARIES}
)

target_include_directories(phenolab-tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Discover tests
include(GoogleTest)
gtest_discover_tests(phenolab-tests
    PROPERTIES TIMEOUT 10  # Timeout de 10 secondes par test
)
