#pragma once
class Shader
{
public:

    Shader(const char* vertexShaderSource, const char* fragmentShaderSource);
    ~Shader();
    unsigned int ID;

    void Use();
};
