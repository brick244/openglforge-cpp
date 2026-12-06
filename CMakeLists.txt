cmake_minimum_required(VERSION 3.20)
project(openglforge-cpp VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE GLF_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# Libreria principale openglforge (include anche glad.c)
add_library(openglforge STATIC ${GLF_SOURCES} src/glad.c
        include/openglforge/VertexBuffer.hpp
        include/openglforge/openglforge.hpp
        src/VertexBuffer.cpp
        include/openglforge/VertexArray.hpp
        src/VertexArray.cpp
        include/openglforge/VertexArray.hpp)

target_include_directories(openglforge PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_options(openglforge PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)

add_library(openglforge::openglforge ALIAS openglforge)

# Eseguibile indipendente per impacchettare gli shader
add_executable(shader_packer tools/shader_packer.cpp)

# Funzione automatica per i progetti che usano openglforge
function(openglforge_pack_shaders TARGET_NAME SHADER_DIR)
    set(GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
    set(GENERATED_HEADER "${GENERATED_DIR}/generated_shaders.hpp")

    file(GLOB GLSL_FILES CONFIGURE_DEPENDS "${SHADER_DIR}/*.glsl")

    add_custom_command(
            OUTPUT "${GENERATED_HEADER}"
            COMMAND shader_packer "${SHADER_DIR}" "${GENERATED_HEADER}"
            DEPENDS shader_packer ${GLSL_FILES}
            COMMENT "Packing GLSL shaders into ${GENERATED_HEADER}"
            VERBATIM
    )

    add_custom_target(${TARGET_NAME}_pack_shaders DEPENDS "${GENERATED_HEADER}")
    add_dependencies(${TARGET_NAME} ${TARGET_NAME}_pack_shaders)
    target_include_directories(${TARGET_NAME} PRIVATE "${GENERATED_DIR}")
endfunction()
