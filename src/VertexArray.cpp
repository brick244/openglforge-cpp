#include "openglforge/VertexArray.hpp"
#include <utility>

namespace glf {

    VertexArray::VertexArray() {
        glGenVertexArrays(1, &m_ID);
    }

    VertexArray::~VertexArray() {
        if (m_ID != 0) {
            glDeleteVertexArrays(1, &m_ID);
        }
    }

    VertexArray::VertexArray(VertexArray&& other) noexcept
        : m_ID(std::exchange(other.m_ID, 0)) {}

    VertexArray& VertexArray::operator=(VertexArray&& other) noexcept {
        if (this != &other) {
            if (m_ID != 0) glDeleteVertexArrays(1, &m_ID);
            m_ID = std::exchange(other.m_ID, 0);
        }
        return *this;
    }

    void VertexArray::Bind() const {
        glBindVertexArray(m_ID);
    }

    void VertexArray::Unbind() const {
        glBindVertexArray(0);
    }

    void VertexArray::LinkAttrib(GLuint layout, GLint numComponents, GLenum type, GLsizei stride, const void* offset) const {
        Bind();
        glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
        glEnableVertexAttribArray(layout);
    }

} // namespace glf
