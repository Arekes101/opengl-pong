#include "Game.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

Game::Game(GLFWwindow* window)
    : window(window)
{
    glfwSetWindowUserPointer(window, this);

    // One call per press, so that holding a key down does not switch the pause on and off.
    glfwSetKeyCallback(window, [](GLFWwindow* source, int key, int, int action, int)
    {
        if (action == GLFW_PRESS)
            static_cast<Game*>(glfwGetWindowUserPointer(source))->onKeyPressed(key);
    });

    glfwSetFramebufferSizeCallback(window, [](GLFWwindow*, int width, int height)
    {
        glViewport(0, 0, width, height);
    });
}

void Game::run()
{
    double lastFrame = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        const double now = glfwGetTime();
        match.update(static_cast<float>(now - lastFrame), playerDirection());
        lastFrame = now;

        renderer.render(match);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void Game::onKeyPressed(int key)
{
    const bool started = match.state == GameState::Playing || match.state == GameState::Paused;

    if (key == GLFW_KEY_ESCAPE)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    else if (key == GLFW_KEY_R && match.state != GameState::Menu)
        match.start();
    else if (key == GLFW_KEY_SPACE && !started)
        match.start();
    else if (key == GLFW_KEY_SPACE || key == GLFW_KEY_P)
        match.togglePause();
}

float Game::playerDirection() const
{
    const auto down = [this](int key) { return glfwGetKey(window, key) == GLFW_PRESS; };

    return static_cast<float>(down(GLFW_KEY_W) || down(GLFW_KEY_UP)) -
           static_cast<float>(down(GLFW_KEY_S) || down(GLFW_KEY_DOWN));
}
