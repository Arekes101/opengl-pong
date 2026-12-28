#include "Game.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <exception>
#include <iostream>

int main()
{
    glfwSetErrorCallback([](int, const char* message) { std::cerr << "GLFW: " << message << '\n'; });

    if (!glfwInit())
        return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Pong", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    int result = 0;

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Could not load OpenGL 3.3.\n";
        result = 1;
    }
    else
    {
        try
        {
            Game(window).run();
        }
        catch (const std::exception& error)
        {
            std::cerr << error.what() << '\n';
            result = 1;
        }
    }

    glfwTerminate();
    return result;
}
