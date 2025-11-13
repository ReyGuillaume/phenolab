cmake_minimum_required(VERSION 3.15)
project(PhenoLab VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_TESTS "Build tests" ON)

# Find OpenGL and GLFW
find_package(OpenGL REQUIRED)

# GLFW via pkg-config ou system
find_package(glfw3 QUIET)
if(NOT glfw3_FOUND)
    # Fallback: essayer de télécharger GLFW
    include(FetchContent)
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.3.8
    )
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)
endif()

# GLEW pour Linux/Windows (pas nécessaire sur macOS)
if(NOT APPLE)
    find_package(GLEW QUIET)
    if(NOT GLEW_FOUND)
        message(WARNING "GLEW not found. On Linux, install libglew-dev")
    endif()
endif()

# ImGui
include(FetchContent)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG docking
)
FetchContent_MakeAvailable(imgui)

# Créer une bibliothèque ImGui avec les backends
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

target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL
)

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
    src/renderer/GLRenderer.cpp
    src/renderer/Camera.cpp
    src/renderer/GenomeEditor.cpp
    src/utils/JsonParser.cpp
    src/utils/GenomeFactory.cpp
)

target_include_directories(phenolab-core PUBLIC
    ${CMAKE_SOURCE_DIR}/src
)

# Lier OpenGL, GLFW et ImGui à phenolab-core
target_link_libraries(phenolab-core PUBLIC
    OpenGL::GL
    glfw
    imgui
)

# GLEW sur Linux/Windows
if(NOT APPLE AND GLEW_FOUND)
    target_link_libraries(phenolab-core PUBLIC GLEW::GLEW)
endif()

# Executable: phenolab-app
add_executable(phenolab-app
    src/main.cpp
)

target_link_libraries(phenolab-app PRIVATE phenolab-core)

# Tests
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
