#include "Shader.h"

#include <glad/glad.h>

#include <stdexcept>
#include <string>

namespace
{
unsigned int compile(GLenum type, const char* source)
{
    const unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char log[512];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        throw std::runtime_error(std::string("Shader error: ") + log);
    }

    return shader;
}
}

Shader::Shader(const char* vertexSource, const char* fragmentSource)
{
    const unsigned int vertexShader = compile(GL_VERTEX_SHADER, vertexSource);
    const unsigned int fragmentShader = compile(GL_FRAGMENT_SHADER, fragmentSource);

    ID = glCreateProgram();
    glAttachShader(ID, vertexShader);
    glAttachShader(ID, fragmentShader);
    glLinkProgram(ID);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int success;
    glGetProgramiv(ID, GL_LINK_STATUS, &success);

    if (!success)
    {
        char log[512];
        glGetProgramInfoLog(ID, sizeof(log), nullptr, log);
        throw std::runtime_error(std::string("Shader linking error: ") + log);
    }
}

Shader::~Shader()
{
    glDeleteProgram(ID);
}

void Shader::use() const
{
    glUseProgram(ID);
}

void Shader::setVec2(const char* name, float x, float y) const
{
    glUniform2f(glGetUniformLocation(ID, name), x, y);
}

void Shader::setVec3(const char* name, float x, float y, float z) const
{
    glUniform3f(glGetUniformLocation(ID, name), x, y, z);
}
