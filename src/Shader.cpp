#include "../include/openglforge/Shader.hpp"
#include <glad/glad.h>
#include <iostream>
Shader::Shader(const char *vertexShaderSource, const char *fragmentShaderSource)
{
    unsigned int vertexID = glCreateShader(GL_VERTEX_SHADER);
    unsigned int fragmentID = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(vertexID, 1, &vertexShaderSource, NULL);
    glShaderSource(fragmentID, 1, &fragmentShaderSource, NULL);
    ID = glCreateProgram();
    glCompileShader(vertexID);
    glCompileShader(fragmentID);
    int  success;
    char infoLog[512];
    glGetShaderiv(vertexID, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(vertexID, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    glGetShaderiv(fragmentID, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(fragmentID, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    glAttachShader(ID, vertexID);
    glAttachShader(ID, fragmentID);
    glLinkProgram(ID);
    glDeleteShader(vertexID);
    glDeleteShader(fragmentID);
}

void Shader::Use()
{
    glUseProgram(ID);
}

Shader::~Shader()
{
    glDeleteProgram(ID);
}
