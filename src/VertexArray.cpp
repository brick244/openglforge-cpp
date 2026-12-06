#include "openglforge/VertexArray.hpp"

namespace glf {

    VertexArray::VertexArray() {
        glGenVertexArrays(1, &m_ID);
    }

    VertexArray::~VertexArray() {
        glDeleteVertexArrays(1, &m_ID);
    }

    void VertexArray::Bind() const {
        glBindVertexArray(m_ID);
    }

    void VertexArray::Unbind() const {
        glBindVertexArray(0);
    }

    void VertexArray::LinkAttrib(unsigned int layout, int numComponents, GLenum type, GLsizeiptr stride, const void* offset) const {
        glVertexAttribPointer(layout, numComponents, type, GL_FALSE, static_cast<GLsizei>(stride), offset);
        glEnableVertexAttribArray(layout);
    }

}
