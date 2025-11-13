cmake_minimum_required(VERSION 3.15)

# Test executable with Google Test
add_executable(phenolab-tests
    core/test_genome.cpp
    core/test_genome_deserialize.cpp
    core/test_phenotype.cpp
    core/test_reproduction_strategy.cpp
    core/test_mutation_policy.cpp
    biology/test_gene.cpp
    biology/test_geneblock.cpp
    developer/test_simple_developer.cpp
    developer/test_lsystem_developer.cpp
    renderer/test_mesh_exporter.cpp
    renderer/test_glrenderer.cpp
    utils/test_build.cpp
    utils/test_genome_factory.cpp
    utils/test_json_parser.cpp
)

target_link_libraries(phenolab-tests PRIVATE
    phenolab-core
    GTest::gtest_main
)

target_include_directories(phenolab-tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

# Discover tests
include(GoogleTest)
gtest_discover_tests(phenolab-tests)
