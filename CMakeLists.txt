cmake_minimum_required(VERSION 3.20)

project(Pong LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Warnings for this project's own code only.
if(MSVC)
    set(PONG_WARNINGS /W4)
else()
    set(PONG_WARNINGS -Wall -Wextra)
endif()

# Lets the program run on a computer without the MinGW libraries.
if(MINGW)
    add_link_options(-static)
endif()

# The rules and the font need no libraries, so the tests build without a window.
add_library(pong_core STATIC
    src/Match.cpp
    src/Font.cpp
)
target_include_directories(pong_core PUBLIC src)
target_compile_options(pong_core PRIVATE ${PONG_WARNINGS})

include(CTest)

if(BUILD_TESTING)
    add_executable(match_test tests/match_test.cpp)
    target_link_libraries(match_test PRIVATE pong_core)
    target_compile_options(match_test PRIVATE ${PONG_WARNINGS})
    add_test(NAME match COMMAND match_test)
endif()

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    src/vertex_shader.glsl
    src/fragment_shader.glsl
)
file(READ src/vertex_shader.glsl VERTEX_SHADER)
file(READ src/fragment_shader.glsl FRAGMENT_SHADER)
configure_file(src/ShaderSources.h.in generated/ShaderSources.h @ONLY)

add_executable(Pong
    src/main.cpp
    src/Game.cpp
    src/Renderer.cpp
    src/Shader.cpp
    src/glad.c
)
target_include_directories(Pong PRIVATE
    include
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)
target_link_libraries(Pong PRIVATE pong_core glfw)
target_compile_options(Pong PRIVATE ${PONG_WARNINGS})
