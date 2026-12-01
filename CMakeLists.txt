cmake_minimum_required(VERSION 3.20)

project(Pong)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

FetchContent_MakeAvailable(glfw)

add_executable(Pong
    src/main.cpp
    src/glad.c
    src/Shader.cpp
    src/Game.cpp
)

target_include_directories(Pong PRIVATE
    include
    src
)

target_link_libraries(Pong PRIVATE
    glfw
)