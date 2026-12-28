#pragma once

#include "Match.h"
#include "Renderer.h"

struct GLFWwindow;

// Connects the window and the keyboard to a match.
class Game
{
public:
    explicit Game(GLFWwindow* window);

    void run();
    void onKeyPressed(int key);

private:
    float playerDirection() const;

    GLFWwindow* window;
    Match match;
    Renderer renderer;
};
