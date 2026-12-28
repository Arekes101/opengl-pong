#pragma once

#include "GameObject.h"
#include "Match.h"
#include "Shader.h"

struct Color
{
    float r;
    float g;
    float b;
};

// Draws a match with OpenGL. Create it after the OpenGL context.
class Renderer
{
public:
    Renderer();
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void render(const Match& match);

private:
    void drawBox(float x, float y, float width, float height, Color color);
    void drawObject(const GameObject& object);
    void drawCourt(const Match& match);
    void drawScore(const Match& match, float y, float scale);
    void drawDigit(int digit, float x, float y, float scale, Color color);

    // Draws text centred on x.
    void drawText(const char* text, float x, float y, float pixelSize, Color color);

    Shader shader;
    unsigned int VAO = 0;
    unsigned int VBO = 0;
};
