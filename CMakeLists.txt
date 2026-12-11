cmake_minimum_required(VERSION 3.26)
project(openglforge VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(shader_packer tools/shader_packer.cpp)
target_compile_features(shader_packer PRIVATE cxx_std_20)

file(GLOB_RECURSE GLF_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_library(openglforge STATIC ${GLF_SOURCES})
add_library(openglforge::openglforge ALIAS openglforge)

target_include_directories(openglforge
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/imgui>
        $<INSTALL_INTERFACE:include>
)

if(EXISTS "${CMAKE_SOURCE_DIR}/include")
    target_include_directories(openglforge PUBLIC "${CMAKE_SOURCE_DIR}/include")
endif()

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
target_link_libraries(openglforge PUBLIC OpenGL::GL glfw)

function(_openglforge_auto_setup)
    get_directory_property(ALL_TARGETS DIRECTORY "${CMAKE_SOURCE_DIR}" BUILDSYSTEM_TARGETS)

    foreach(target IN LISTS ALL_TARGETS)
        get_target_property(TYPE ${target} TYPE)
        if(TYPE STREQUAL "EXECUTABLE")
            get_target_property(LIBS ${target} LINK_LIBRARIES)
            if("openglforge" IN_LIST LIBS OR "openglforge::openglforge" IN_LIST LIBS)

                set(GENERATED_DIR "${CMAKE_BINARY_DIR}/generated/${target}")
                set(GENERATED_HEADER "${GENERATED_DIR}/ShaderSources.hpp")

                file(GLOB_RECURSE GLSL_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/glsl/*.glsl")

                add_custom_command(
                        OUTPUT "${GENERATED_HEADER}"
                        COMMAND ${CMAKE_COMMAND} -E make_directory "${GENERATED_DIR}"
                        COMMAND $<TARGET_FILE:shader_packer> "${CMAKE_SOURCE_DIR}/glsl" "${GENERATED_HEADER}"
                        DEPENDS shader_packer ${GLSL_FILES}
                        COMMENT "[openglforge] Packing GLSL shaders into ${GENERATED_HEADER}"
                )

                target_sources(${target} PRIVATE "${GENERATED_HEADER}")
                target_include_directories(${target} PRIVATE "${GENERATED_DIR}")

                if(EXISTS "${CMAKE_SOURCE_DIR}/assets" AND NOT TARGET ${target}_copy_assets)
                    add_custom_target(${target}_copy_assets ALL
                            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
                            "${CMAKE_SOURCE_DIR}/assets"
                            "$<TARGET_FILE_DIR:${target}>/assets"
                            COMMENT "[openglforge] Syncing assets to $<TARGET_FILE_DIR:${target}>/assets"
                    )
                    add_dependencies(${target} ${target}_copy_assets)
                endif()

            endif()
        endif()
    endforeach()
endfunction()

cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL _openglforge_auto_setup)
