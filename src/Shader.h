#pragma once

class Shader
{
public:
    // Throws std::runtime_error if the source does not compile.
    Shader(const char* vertexSource, const char* fragmentSource);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;

    void setVec2(const char* name, float x, float y) const;
    void setVec3(const char* name, float x, float y, float z) const;

private:
    unsigned int ID;
};
