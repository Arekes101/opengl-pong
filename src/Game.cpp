#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Game.h"

#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstring>

// ============================================================
// CONSTRUCTOR
// ============================================================

Game::Game(GLFWwindow* window)
    : window(window),
      shader("src/vertex_shader.glsl", "src/fragment_shader.glsl"),
      VAO(0),
      VBO(0),

      player(-0.85f, 0.0f, 0.025f, 0.25f, 0.0f, 0.8f, 1.0f),
      opponent(0.85f, 0.0f, 0.025f, 0.25f, 1.0f, 0.3f, 0.3f),
      ball(0.0f, 0.0f, 0.025f, 0.025f, 1.0f, 1.0f, 1.0f),
      centerLine(0.0f, 0.0f, 0.005f, 0.04f, 0.5f, 0.5f, 0.5f),

      ballVelocityX(0.7f),
      ballVelocityY(0.3f),
      ballSpeed(0.7f),

      deltaTime(0.0f),
      lastFrame(0.0f),

      playerScore(0),
      opponentScore(0),

      state(MENU),

      textPixelSize(0.012f)
{
    float vertices[] =
    {
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.5f,  0.5f,

        -0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        2 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    resetBall();
}

// ============================================================
// GAME LOOP
// ============================================================

void Game::run()
{
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();

        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput();
        update();
        render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

// ============================================================
// INPUT
// ============================================================

void Game::processInput()
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    handleStateInput();

    if (state != PLAYING)
        return;

    float playerSpeed = 1.0f;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        player.y += playerSpeed * deltaTime;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        player.y -= playerSpeed * deltaTime;
    }

    // Keep player inside the screen

    float halfHeight = player.height / 2.0f;

    player.y = std::clamp(
        player.y,
        -1.0f + halfHeight,
        1.0f - halfHeight
    );
}

// ============================================================
// STATE INPUT
// ============================================================

void Game::handleStateInput()
{
    // MENU

    if (state == MENU)
    {
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        {
            state = PLAYING;
            resetBall();
        }
    }

    // PAUSED

    else if (state == PAUSED)
    {
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        {
            state = PLAYING;
        }

        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        {
            restartGame();
        }
    }

    // GAME OVER

    else if (state == GAME_OVER)
    {
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        {
            restartGame();
        }

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        {
            restartGame();
        }
    }

    // PLAYING

    else if (state == PLAYING)
    {
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
        {
            state = PAUSED;
        }
    }
}

// ============================================================
// UPDATE
// ============================================================

void Game::update()
{
    if (state != PLAYING)
        return;

    updateOpponent();
    updateBall();
}

// ============================================================
// AI
// ============================================================

void Game::updateOpponent()
{
    float predictedY = predictBallY();

    float difference = predictedY - opponent.y;

    float aiSpeed = 0.9f;

    if (std::abs(difference) > 0.05f)
    {
        if (difference > 0)
        {
            opponent.y += aiSpeed * deltaTime;
        }
        else
        {
            opponent.y -= aiSpeed * deltaTime;
        }
    }

    float halfHeight = opponent.height / 2.0f;

    opponent.y = std::clamp(
        opponent.y,
        -1.0f + halfHeight,
        1.0f - halfHeight
    );
}

// ============================================================
// PREDICT BALL POSITION
// ============================================================

float Game::predictBallY()
{
    if (ballVelocityX < 0)
        return ball.y;

    float distance = opponent.x - ball.x;

    float time = distance / ballVelocityX;

    float predictedY = ball.y + ballVelocityY * time;

    while (predictedY > 1.0f || predictedY < -1.0f)
    {
        if (predictedY > 1.0f)
        {
            predictedY = 2.0f - predictedY;
        }
        else
        {
            predictedY = -2.0f - predictedY;
        }
    }

    return predictedY;
}

// ============================================================
// BALL UPDATE
// ============================================================

void Game::updateBall()
{
    ball.x += ballVelocityX * deltaTime;
    ball.y += ballVelocityY * deltaTime;

    // Top and bottom collision

    if (ball.y + ball.height / 2 >= 1.0f)
    {
        ball.y = 1.0f - ball.height / 2;
        ballVelocityY *= -1.0f;
    }

    if (ball.y - ball.height / 2 <= -1.0f)
    {
        ball.y = -1.0f + ball.height / 2;
        ballVelocityY *= -1.0f;
    }

    // Player collision

    if (collision(ball, player) && ballVelocityX < 0)
    {
        ball.x = player.x + player.width / 2 + ball.width / 2;

        bounceFromPaddle(player);
    }

    // Opponent collision

    if (collision(ball, opponent) && ballVelocityX > 0)
    {
        ball.x = opponent.x - opponent.width / 2 - ball.width / 2;

        bounceFromPaddle(opponent);
    }

    // Player scores

    if (ball.x > 1.0f)
    {
        playerScore++;

        if (playerScore >= 5)
        {
            state = GAME_OVER;
        }
        else
        {
            resetBall();
        }
    }

    // Opponent scores

    if (ball.x < -1.0f)
    {
        opponentScore++;

        if (opponentScore >= 5)
        {
            state = GAME_OVER;
        }
        else
        {
            resetBall();
        }
    }
}

// ============================================================
// COLLISION
// ============================================================

bool Game::collision(GameObject& a, GameObject& b)
{
    return
        a.x + a.width / 2 > b.x - b.width / 2 &&
        a.x - a.width / 2 < b.x + b.width / 2 &&
        a.y + a.height / 2 > b.y - b.height / 2 &&
        a.y - a.height / 2 < b.y + b.height / 2;
}

// ============================================================
// PADDLE BOUNCE
// ============================================================

void Game::bounceFromPaddle(GameObject& paddle)
{
    float hit = ball.y - paddle.y;

    float normalized = hit / (paddle.height / 2);

    normalized = std::clamp(normalized, -1.0f, 1.0f);

    float maxAngle = 60.0f * 3.14159f / 180.0f;

    float angle = normalized * maxAngle;

    float direction = paddle.x < 0 ? 1.0f : -1.0f;

    ballVelocityX = direction * ballSpeed * cos(angle);

    ballVelocityY = ballSpeed * sin(angle);

    // Increase ball speed slightly

    ballSpeed += 0.03f;

    float speed = sqrt(
        ballVelocityX * ballVelocityX +
        ballVelocityY * ballVelocityY
    );

    ballVelocityX = ballVelocityX / speed * ballSpeed;
    ballVelocityY = ballVelocityY / speed * ballSpeed;
}

// ============================================================
// RESET BALL
// ============================================================

void Game::resetBall()
{
    ball.x = 0.0f;
    ball.y = 0.0f;

    ballSpeed = 0.7f;

    ballVelocityX = (rand() % 2 == 0) ? 0.7f : -0.7f;

    ballVelocityY = ((rand() % 100) / 100.0f - 0.5f) * 0.7f;
}

// ============================================================
// RESTART GAME
// ============================================================

void Game::restartGame()
{
    playerScore = 0;
    opponentScore = 0;

    player.y = 0.0f;
    opponent.y = 0.0f;

    resetBall();

    state = PLAYING;
}

// ============================================================
// DRAW OBJECT
// ============================================================

void Game::drawObject(GameObject& object)
{
    shader.use();

    shader.setVec2("position", object.x, object.y);

    shader.setVec2("size", object.width, object.height);

    shader.setVec3(
        "objectColor",
        object.r,
        object.g,
        object.b
    );

    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
}

// ============================================================
// DRAW DIGIT
// ============================================================

void Game::drawDigit(
    int digit,
    float x,
    float y,
    float scale,
    float r,
    float g,
    float b
)
{
    bool segments[7] = { false };

    switch (digit)
    {
        case 0:
            segments[0] = true;
            segments[1] = true;
            segments[2] = true;
            segments[3] = true;
            segments[4] = true;
            segments[5] = true;
            break;

        case 1:
            segments[1] = true;
            segments[2] = true;
            break;

        case 2:
            segments[0] = true;
            segments[1] = true;
            segments[6] = true;
            segments[4] = true;
            segments[3] = true;
            break;

        case 3:
            segments[0] = true;
            segments[1] = true;
            segments[2] = true;
            segments[3] = true;
            segments[6] = true;
            break;

        case 4:
            segments[5] = true;
            segments[6] = true;
            segments[1] = true;
            segments[2] = true;
            break;

        case 5:
            segments[0] = true;
            segments[5] = true;
            segments[6] = true;
            segments[2] = true;
            segments[3] = true;
            break;

        case 6:
            segments[0] = true;
            segments[5] = true;
            segments[6] = true;
            segments[2] = true;
            segments[3] = true;
            segments[4] = true;
            break;

        case 7:
            segments[0] = true;
            segments[1] = true;
            segments[2] = true;
            break;

        case 8:
            for (int i = 0; i < 7; i++)
                segments[i] = true;
            break;

        case 9:
            segments[0] = true;
            segments[1] = true;
            segments[2] = true;
            segments[3] = true;
            segments[5] = true;
            segments[6] = true;
            break;
    }

    float thickness = scale * 0.15f;

    float length = scale;

    GameObject segment(
        0, 0,
        length,
        thickness,
        r, g, b
    );

    // Top

    if (segments[0])
    {
        segment.x = x;
        segment.y = y + scale;
        drawObject(segment);
    }

    // Upper right

    if (segments[1])
    {
        segment.x = x + scale / 2;
        segment.y = y + scale / 2;
        segment.width = thickness;
        segment.height = length;

        drawObject(segment);
    }

    // Lower right

    if (segments[2])
    {
        segment.x = x + scale / 2;
        segment.y = y - scale / 2;
        segment.width = thickness;
        segment.height = length;

        drawObject(segment);
    }

    // Bottom

    if (segments[3])
    {
        segment.x = x;
        segment.y = y - scale;
        segment.width = length;
        segment.height = thickness;

        drawObject(segment);
    }

    // Lower left

    if (segments[4])
    {
        segment.x = x - scale / 2;
        segment.y = y - scale / 2;
        segment.width = thickness;
        segment.height = length;

        drawObject(segment);
    }

    // Upper left

    if (segments[5])
    {
        segment.x = x - scale / 2;
        segment.y = y + scale / 2;
        segment.width = thickness;
        segment.height = length;

        drawObject(segment);
    }

    // Middle

    if (segments[6])
    {
        segment.x = x;
        segment.y = y;
        segment.width = length;
        segment.height = thickness;

        drawObject(segment);
    }
}

// ============================================================
// DRAW SCORE
// ============================================================

void Game::drawScore()
{
    float scale = 0.07f;

    drawDigit(
        playerScore,
        -0.25f,
        0.75f,
        scale,
        0.0f,
        0.8f,
        1.0f
    );

    drawDigit(
        opponentScore,
        0.25f,
        0.75f,
        scale,
        1.0f,
        0.3f,
        0.3f
    );
}

// ============================================================
// BITMAP FONT
// 5 x 7 characters
// ============================================================

void Game::drawCharacter(
    char character,
    float x,
    float y,
    float pixelSize,
    float r,
    float g,
    float b
)
{
    unsigned char pattern[7] = { 0 };

    switch (character)
    {
        case 'A':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 31;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 17;
            break;

        case 'B':
            pattern[0] = 30;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 30;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 30;
            break;

        case 'C':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 16;
            pattern[3] = 16;
            pattern[4] = 16;
            pattern[5] = 17;
            pattern[6] = 14;
            break;

        case 'D':
            pattern[0] = 30;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 17;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 30;
            break;

        case 'E':
            pattern[0] = 31;
            pattern[1] = 16;
            pattern[2] = 16;
            pattern[3] = 30;
            pattern[4] = 16;
            pattern[5] = 16;
            pattern[6] = 31;
            break;

        case 'F':
            pattern[0] = 31;
            pattern[1] = 16;
            pattern[2] = 16;
            pattern[3] = 30;
            pattern[4] = 16;
            pattern[5] = 16;
            pattern[6] = 16;
            break;

        case 'G':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 16;
            pattern[3] = 23;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 15;
            break;

        case 'H':
            pattern[0] = 17;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 31;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 17;
            break;

        case 'I':
            pattern[0] = 31;
            pattern[1] = 4;
            pattern[2] = 4;
            pattern[3] = 4;
            pattern[4] = 4;
            pattern[5] = 4;
            pattern[6] = 31;
            break;

        case 'J':
            pattern[0] = 7;
            pattern[1] = 2;
            pattern[2] = 2;
            pattern[3] = 2;
            pattern[4] = 18;
            pattern[5] = 18;
            pattern[6] = 12;
            break;

        case 'K':
            pattern[0] = 17;
            pattern[1] = 18;
            pattern[2] = 20;
            pattern[3] = 24;
            pattern[4] = 20;
            pattern[5] = 18;
            pattern[6] = 17;
            break;

        case 'L':
            pattern[0] = 16;
            pattern[1] = 16;
            pattern[2] = 16;
            pattern[3] = 16;
            pattern[4] = 16;
            pattern[5] = 16;
            pattern[6] = 31;
            break;

        case 'M':
            pattern[0] = 17;
            pattern[1] = 27;
            pattern[2] = 21;
            pattern[3] = 21;
            pattern[4] = 21;
            pattern[5] = 17;
            pattern[6] = 17;
            break;

        case 'N':
            pattern[0] = 17;
            pattern[1] = 25;
            pattern[2] = 21;
            pattern[3] = 19;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 17;
            break;

        case 'O':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 17;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 14;
            break;

        case 'P':
            pattern[0] = 30;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 30;
            pattern[4] = 16;
            pattern[5] = 16;
            pattern[6] = 16;
            break;

        case 'Q':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 17;
            pattern[4] = 21;
            pattern[5] = 18;
            pattern[6] = 13;
            break;

        case 'R':
            pattern[0] = 30;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 30;
            pattern[4] = 20;
            pattern[5] = 18;
            pattern[6] = 17;
            break;

        case 'S':
            pattern[0] = 15;
            pattern[1] = 16;
            pattern[2] = 16;
            pattern[3] = 14;
            pattern[4] = 1;
            pattern[5] = 1;
            pattern[6] = 30;
            break;

        case 'T':
            pattern[0] = 31;
            pattern[1] = 4;
            pattern[2] = 4;
            pattern[3] = 4;
            pattern[4] = 4;
            pattern[5] = 4;
            pattern[6] = 4;
            break;

        case 'U':
            pattern[0] = 17;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 17;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 14;
            break;

        case 'V':
            pattern[0] = 17;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 17;
            pattern[4] = 17;
            pattern[5] = 10;
            pattern[6] = 4;
            break;

        case 'W':
            pattern[0] = 17;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 21;
            pattern[4] = 21;
            pattern[5] = 21;
            pattern[6] = 10;
            break;

        case 'X':
            pattern[0] = 17;
            pattern[1] = 17;
            pattern[2] = 10;
            pattern[3] = 4;
            pattern[4] = 10;
            pattern[5] = 17;
            pattern[6] = 17;
            break;

        case 'Y':
            pattern[0] = 17;
            pattern[1] = 17;
            pattern[2] = 10;
            pattern[3] = 4;
            pattern[4] = 4;
            pattern[5] = 4;
            pattern[6] = 4;
            break;

        case 'Z':
            pattern[0] = 31;
            pattern[1] = 1;
            pattern[2] = 2;
            pattern[3] = 4;
            pattern[4] = 8;
            pattern[5] = 16;
            pattern[6] = 31;
            break;

        case '0':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 19;
            pattern[3] = 21;
            pattern[4] = 25;
            pattern[5] = 17;
            pattern[6] = 14;
            break;

        case '1':
            pattern[0] = 4;
            pattern[1] = 12;
            pattern[2] = 4;
            pattern[3] = 4;
            pattern[4] = 4;
            pattern[5] = 4;
            pattern[6] = 14;
            break;

        case '2':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 1;
            pattern[3] = 2;
            pattern[4] = 4;
            pattern[5] = 8;
            pattern[6] = 31;
            break;

        case '3':
            pattern[0] = 30;
            pattern[1] = 1;
            pattern[2] = 1;
            pattern[3] = 14;
            pattern[4] = 1;
            pattern[5] = 1;
            pattern[6] = 30;
            break;

        case '4':
            pattern[0] = 2;
            pattern[1] = 6;
            pattern[2] = 10;
            pattern[3] = 18;
            pattern[4] = 31;
            pattern[5] = 2;
            pattern[6] = 2;
            break;

        case '5':
            pattern[0] = 31;
            pattern[1] = 16;
            pattern[2] = 16;
            pattern[3] = 30;
            pattern[4] = 1;
            pattern[5] = 1;
            pattern[6] = 30;
            break;

        case '6':
            pattern[0] = 14;
            pattern[1] = 16;
            pattern[2] = 16;
            pattern[3] = 30;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 14;
            break;

        case '7':
            pattern[0] = 31;
            pattern[1] = 1;
            pattern[2] = 2;
            pattern[3] = 4;
            pattern[4] = 8;
            pattern[5] = 8;
            pattern[6] = 8;
            break;

        case '8':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 14;
            pattern[4] = 17;
            pattern[5] = 17;
            pattern[6] = 14;
            break;

        case '9':
            pattern[0] = 14;
            pattern[1] = 17;
            pattern[2] = 17;
            pattern[3] = 15;
            pattern[4] = 1;
            pattern[5] = 1;
            pattern[6] = 14;
            break;

        case '-':
            pattern[3] = 14;
            break;

        case ':':
            pattern[2] = 4;
            pattern[4] = 4;
            break;

        case '.':
            pattern[6] = 4;
            break;

        case '!':
            pattern[0] = 4;
            pattern[1] = 4;
            pattern[2] = 4;
            pattern[3] = 4;
            pattern[4] = 4;
            pattern[6] = 4;
            break;

        case ' ':
            break;

        default:
            break;
    }

    float pixelWidth = pixelSize;
    float pixelHeight = pixelSize;

    for (int row = 0; row < 7; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (pattern[row] & (1 << (4 - col)))
            {
                GameObject pixel(
                    x + col * pixelWidth,
                    y - row * pixelHeight,
                    pixelWidth * 0.8f,
                    pixelHeight * 0.8f,
                    r, g, b
                );

                drawObject(pixel);
            }
        }
    }
}

// ============================================================
// DRAW TEXT
// ============================================================

void Game::drawText(
    const char* text,
    float x,
    float y,
    float pixelSize,
    float r,
    float g,
    float b
)
{
    float characterSpacing = pixelSize * 6.0f;

    for (int i = 0; text[i] != '\0'; i++)
    {
        drawCharacter(
            text[i],
            x + i * characterSpacing,
            y,
            pixelSize,
            r,
            g,
            b
        );
    }
}

// ============================================================
// RENDER
// ============================================================

void Game::render()
{
    glClearColor(0.04f, 0.05f, 0.08f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    // Center line

    if (state == PLAYING || state == PAUSED)
    {
        for (int i = 0; i < 20; i++)
        {
            GameObject dash(
                0.0f,
                -0.95f + i * 0.1f,
                0.008f,
                0.035f,
                0.3f,
                0.3f,
                0.35f
            );

            drawObject(dash);
        }
    }

    // Gameplay

    if (state == PLAYING || state == PAUSED)
    {
        drawObject(player);
        drawObject(opponent);
        drawObject(ball);

        drawScore();

        drawText(
            "PLAYER",
            -0.95f,
            0.88f,
            0.008f,
            0.0f,
            0.8f,
            1.0f
        );

        drawText(
            "AI",
            0.72f,
            0.88f,
            0.008f,
            1.0f,
            0.3f,
            0.3f
        );
    }

    // MENU

    if (state == MENU)
    {
        drawText(
            "PONG",
            -0.12f,
            0.35f,
            0.025f,
            0.0f,
            0.8f,
            1.0f
        );

        drawText(
            "CLASSIC ARCADE",
            -0.30f,
            0.10f,
            0.012f,
            0.7f,
            0.7f,
            0.8f
        );

        drawText(
            "PRESS SPACE",
            -0.25f,
            -0.25f,
            0.012f,
            1.0f,
            1.0f,
            1.0f
        );

        drawText(
            "W AND S TO MOVE",
            -0.30f,
            -0.45f,
            0.009f,
            0.5f,
            0.6f,
            0.7f
        );

        drawText(
            "FIRST TO 5 WINS",
            -0.30f,
            -0.60f,
            0.009f,
            0.5f,
            0.6f,
            0.7f
        );
    }

    // PAUSED

    if (state == PAUSED)
    {
        drawText(
            "PAUSED",
            -0.20f,
            0.10f,
            0.018f,
            1.0f,
            1.0f,
            0.3f
        );

        drawText(
            "SPACE TO RESUME",
            -0.32f,
            -0.15f,
            0.009f,
            1.0f,
            1.0f,
            1.0f
        );

        drawText(
            "R TO RESTART",
            -0.27f,
            -0.35f,
            0.009f,
            0.7f,
            0.7f,
            0.8f
        );
    }

    // GAME OVER

    if (state == GAME_OVER)
    {
        drawText(
            "GAME OVER",
            -0.32f,
            0.35f,
            0.018f,
            1.0f,
            0.3f,
            0.3f
        );

        if (playerScore > opponentScore)
        {
            drawText(
                "YOU WIN",
                -0.22f,
                0.05f,
                0.015f,
                0.0f,
                1.0f,
                0.5f
            );
        }
        else
        {
            drawText(
                "YOU LOSE",
                -0.25f,
                0.05f,
                0.015f,
                1.0f,
                0.3f,
                0.3f
            );
        }

        drawDigit(
            playerScore,
            -0.25f,
            -0.30f,
            0.08f,
            0.0f,
            0.8f,
            1.0f
        );

        drawDigit(
            opponentScore,
            0.25f,
            -0.30f,
            0.08f,
            1.0f,
            0.3f,
            0.3f
        );

        drawText(
            "PRESS R TO PLAY AGAIN",
            -0.40f,
            -0.65f,
            0.009f,
            1.0f,
            1.0f,
            1.0f
        );
    }
}