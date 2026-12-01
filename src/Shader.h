#pragma once

#include <string>

class Shader
{
public:
    unsigned int ID;

    Shader(const char* vertexPath, const char* fragmentPath);

    void use();

    void setVec2(const char* name, float x, float y);
    void setVec3(const char* name, float x, float y, float z);
};