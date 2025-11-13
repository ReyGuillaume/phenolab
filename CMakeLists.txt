cmake_minimum_required(VERSION 3.15)
project(PhenoLab VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_TESTS "Build tests" ON)

# Google Test
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    enable_testing()
    include(GoogleTest)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)

# Library: phenolab-core
add_library(phenolab-core STATIC
    src/core/Genome.cpp
    src/core/Phenotype.cpp
    src/core/ReproductionStrategy.cpp
    src/core/MutationPolicy.cpp
    src/biology/Gene.cpp
    src/biology/GeneBlock.cpp
    src/developer/Developer.cpp
    src/developer/SimpleDeveloper.cpp
    src/developer/LSystemDeveloper.cpp
    src/renderer/Renderer.cpp
    src/renderer/MeshExporter.cpp
    src/utils/JsonParser.cpp
    src/utils/GenomeFactory.cpp
)

target_include_directories(phenolab-core PUBLIC
    ${CMAKE_SOURCE_DIR}/src
)

# Executable: phenolab-app
add_executable(phenolab-app
    src/main.cpp
)

target_link_libraries(phenolab-app PRIVATE phenolab-core)

# Tests
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
