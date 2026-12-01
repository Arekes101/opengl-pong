#pragma once

class GameObject
{
public:
    float x;
    float y;
    float width;
    float height;

    float r;
    float g;
    float b;

    GameObject(
        float x,
        float y,
        float width,
        float height,
        float r = 1.0f,
        float g = 1.0f,
        float b = 1.0f
    )
        : x(x),
          y(y),
          width(width),
          height(height),
          r(r),
          g(g),
          b(b)
    {
    }
};