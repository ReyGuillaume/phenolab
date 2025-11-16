cmake_minimum_required(VERSION 3.15)
project(PhenoLab VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_TESTS "Build tests" ON)

include(FetchContent)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.8
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)
FetchContent_MakeAvailable(glm)

# Dear ImGui
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.1
)
FetchContent_MakeAvailable(imgui)

# nlohmann/json
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

# Google Test
if(BUILD_TESTS)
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

# Note: Les répertoires suivants sont prêts pour le système Evo-Devo (Phase 2+):
# - src/core/evo/     : GenomeEvo, Embryo, DeveloperEvo, GenomeEvoParser
# - src/biology/      : Cell, Morphogen, MeshGenerator
# - tests/evo/        : Tests unitaires du système Evo-Devo
# Les fichiers seront ajoutés à phenolab-core au fur et à mesure de leur implémentation.

# ImGui as a library
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui PUBLIC glfw)

# Library: phenolab-core
add_library(phenolab-core STATIC
    src/core/Phenotype.cpp
    src/core/evo/GenomeEvo.cpp
    src/core/evo/GenomeEvoParser.cpp
    src/core/evo/Embryo.cpp
    src/core/evo/DeveloperEvo.cpp
    src/biology/Cell.cpp
    src/biology/Morphogen.cpp
    src/biology/MeshGenerator.cpp
    src/renderer/GLMesh.cpp
    src/renderer/MeshBuilder.cpp
    src/renderer/Shader.cpp
    src/renderer/OrbitCamera.cpp
    src/renderer/InputManager.cpp
    src/renderer/RayCaster.cpp
    src/ui/EditorPanel.cpp
    src/ui/Viewport3D.cpp
    src/ui/SimulationController.cpp
)

target_include_directories(phenolab-core PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(phenolab-core PUBLIC nlohmann_json::nlohmann_json glm::glm imgui OpenGL::GL)

# Executable: phenolab-app
add_executable(phenolab-app
    src/main.cpp
)

target_link_libraries(phenolab-app PRIVATE phenolab-core glfw imgui)

# OpenGL (déjà linké via phenolab-core)
find_package(OpenGL REQUIRED)

# Tests
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
