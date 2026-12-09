#include "openglforge/Shader.hpp"
#include <iostream>
#include <utility>

namespace glf {

Shader::Shader(std::string_view vertexSource, std::string_view fragmentSource) {
    const char* vShaderCode = vertexSource.data();
    const char* fShaderCode = fragmentSource.data();

    int success = 0;
    char infoLog[512];

    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, nullptr);
    glCompileShader(vertex);
    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertex, 512, nullptr, infoLog);
        std::cerr << "[Shader] Error Vertex Shader:\n" << infoLog << '\n';
    }

    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, nullptr);
    glCompileShader(fragment);
    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragment, 512, nullptr, infoLog);
        std::cerr << "[Shader] Error Fragment Shader:\n" << infoLog << '\n';
    }

    m_ID = glCreateProgram();
    glAttachShader(m_ID, vertex);
    glAttachShader(m_ID, fragment);
    glLinkProgram(m_ID);
    glGetProgramiv(m_ID, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(m_ID, 512, nullptr, infoLog);
        std::cerr << "[Shader] Error Linking Program:\n" << infoLog << '\n';
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

Shader::~Shader() {
    if (m_ID != 0) {
        glDeleteProgram(m_ID);
    }
}

Shader::Shader(Shader&& other) noexcept
    : m_ID(std::exchange(other.m_ID, 0)) {}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        if (m_ID != 0) glDeleteProgram(m_ID);
        m_ID = std::exchange(other.m_ID, 0);
    }
    return *this;
}

void Shader::Use() const {
    glUseProgram(m_ID);
}

void Shader::SetBool(std::string_view name, bool value) const {
    glUniform1i(glGetUniformLocation(m_ID, name.data()), static_cast<int>(value));
}

void Shader::SetInt(std::string_view name, int value) const {
    glUniform1i(glGetUniformLocation(m_ID, name.data()), value);
}

void Shader::SetFloat(std::string_view name, float value) const {
    glUniform1f(glGetUniformLocation(m_ID, name.data()), value);
}

} // namespace glf
