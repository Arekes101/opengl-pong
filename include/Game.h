#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "GameObject.h"
#include "Shader.h"

enum GameState
{
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

class Game
{
private:
    GLFWwindow* window;
    Shader shader;

    unsigned int VAO;
    unsigned int VBO;

    GameObject player;
    GameObject opponent;
    GameObject ball;
    GameObject centerLine;

    float ballVelocityX;
    float ballVelocityY;
    float ballSpeed;

    float deltaTime;
    float lastFrame;

    int playerScore;
    int opponentScore;

    GameState state;

    // Text rendering
    float textPixelSize;

public:
    Game(GLFWwindow* window);
    void run();

private:
    void processInput();
    void update();
    void render();

    void updateOpponent();
    void updateBall();

    float predictBallY();

    bool collision(GameObject& a, GameObject& b);
    void bounceFromPaddle(GameObject& paddle);

    void resetBall();
    void restartGame();

    void drawObject(GameObject& object);

    void drawScore();
    void drawDigit(
        int digit,
        float x,
        float y,
        float scale,
        float r,
        float g,
        float b
    );

    // Text rendering
    void drawText(
        const char* text,
        float x,
        float y,
        float pixelSize,
        float r,
        float g,
        float b
    );

    void drawCharacter(
        char character,
        float x,
        float y,
        float pixelSize,
        float r,
        float g,
        float b
    );

    void handleStateInput();
};