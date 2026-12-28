#include "Renderer.h"

#include "Font.h"
#include "ShaderSources.h"

#include <glad/glad.h>

#include <cstring>

namespace
{
constexpr Color Blue{0.0f, 0.8f, 1.0f};
constexpr Color Red{1.0f, 0.3f, 0.3f};
constexpr Color Green{0.0f, 1.0f, 0.5f};
constexpr Color Yellow{1.0f, 1.0f, 0.3f};
constexpr Color White{1.0f, 1.0f, 1.0f};
constexpr Color Gray{0.6f, 0.65f, 0.75f};
constexpr Color DarkGray{0.3f, 0.3f, 0.35f};
}

Renderer::Renderer()
    : shader(VertexShaderSource, FragmentShaderSource)
{
    const float vertices[] =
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
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
}

Renderer::~Renderer()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Renderer::render(const Match& match)
{
    glClearColor(0.04f, 0.05f, 0.08f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader.use();
    glBindVertexArray(VAO);

    switch (match.state)
    {
        case GameState::Menu:
            drawText("PONG", 0.0f, 0.35f, 0.025f, Blue);
            drawText("CLASSIC ARCADE", 0.0f, 0.10f, 0.012f, Gray);
            drawText("PRESS SPACE", 0.0f, -0.25f, 0.012f, White);
            drawText("W AND S TO MOVE", 0.0f, -0.45f, 0.009f, Gray);
            drawText("FIRST TO 5 WINS", 0.0f, -0.60f, 0.009f, Gray);
            break;

        case GameState::Playing:
            drawCourt(match);
            break;

        case GameState::Paused:
            drawCourt(match);
            drawText("PAUSED", 0.0f, 0.10f, 0.018f, Yellow);
            drawText("SPACE TO RESUME", 0.0f, -0.15f, 0.009f, White);
            drawText("R TO RESTART", 0.0f, -0.35f, 0.009f, Gray);
            break;

        case GameState::GameOver:
            drawText("GAME OVER", 0.0f, 0.35f, 0.018f, Red);

            if (match.playerScore > match.opponentScore)
                drawText("YOU WIN", 0.0f, 0.05f, 0.015f, Green);
            else
                drawText("YOU LOSE", 0.0f, 0.05f, 0.015f, Red);

            drawScore(match, -0.30f, 0.08f);
            drawText("PRESS R TO PLAY AGAIN", 0.0f, -0.65f, 0.009f, White);
            break;
    }
}

void Renderer::drawCourt(const Match& match)
{
    // The line stops below the score and leaves room for the pause text.
    for (int i = 0; i < 20; i++)
    {
        const float y = -0.95f + i * 0.1f;

        if (match.state == GameState::Paused && y > -0.5f && y < 0.2f)
            continue;

        drawBox(0.0f, y, 0.008f, 0.035f, DarkGray);
    }

    drawObject(match.player);
    drawObject(match.opponent);

    if (match.state == GameState::Playing)
        drawObject(match.ball);

    drawScore(match, 0.75f, 0.07f);
    drawText("PLAYER", -0.82f, 0.88f, 0.008f, Blue);
    drawText("AI", 0.82f, 0.88f, 0.008f, Red);
}

void Renderer::drawScore(const Match& match, float y, float scale)
{
    drawDigit(match.playerScore, -0.25f, y, scale, Blue);
    drawDigit(match.opponentScore, 0.25f, y, scale, Red);
}

void Renderer::drawObject(const GameObject& object)
{
    drawBox(object.x, object.y, object.width, object.height, {object.r, object.g, object.b});
}

void Renderer::drawBox(float x, float y, float width, float height, Color color)
{
    shader.setVec2("position", x, y);
    shader.setVec2("size", width, height);
    shader.setVec3("objectColor", color.r, color.g, color.b);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

// Digits look like a seven-segment display.
void Renderer::drawDigit(int digit, float x, float y, float scale, Color color)
{
    if (digit < 0 || digit > 9)
        return;

    // Top, upper right, lower right, bottom, lower left, upper left, middle.
    static const char* const segments[10] =
    {
        "1111110", "0110000", "1101101", "1111001", "0110011",
        "1011011", "1011111", "1110000", "1111111", "1111011"
    };

    const char* on = segments[digit];
    const float thickness = scale * 0.15f;
    const float half = scale / 2;

    if (on[0] == '1') drawBox(x, y + scale, scale, thickness, color);
    if (on[1] == '1') drawBox(x + half, y + half, thickness, scale, color);
    if (on[2] == '1') drawBox(x + half, y - half, thickness, scale, color);
    if (on[3] == '1') drawBox(x, y - scale, scale, thickness, color);
    if (on[4] == '1') drawBox(x - half, y - half, thickness, scale, color);
    if (on[5] == '1') drawBox(x - half, y + half, thickness, scale, color);
    if (on[6] == '1') drawBox(x, y, scale, thickness, color);
}

void Renderer::drawText(const char* text, float x, float y, float pixelSize, Color color)
{
    // Each character is five pixels wide with a gap of one.
    const float width = (std::strlen(text) * 6 - 1) * pixelSize;
    float left = x - width / 2 + pixelSize / 2;

    for (; *text; text++, left += 6 * pixelSize)
    {
        const Glyph& glyph = glyphFor(*text);

        for (int row = 0; row < 7; row++)
            for (int column = 0; column < 5; column++)
                if (glyph[row] & (1 << (4 - column)))
                    drawBox(left + column * pixelSize, y - row * pixelSize, pixelSize * 0.8f, pixelSize * 0.8f, color);
    }
}
