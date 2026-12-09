#include "openglforge/IndexBuffer.hpp"
#include <utility>

namespace glf {

    IndexBuffer::IndexBuffer(const unsigned int* indices, GLsizei count, GLenum usage)
        : m_Count(count) {
        glGenBuffers(1, &m_ID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * static_cast<GLsizeiptr>(sizeof(unsigned int)), indices, usage);
    }

    IndexBuffer::~IndexBuffer() {
        if (m_ID != 0) {
            glDeleteBuffers(1, &m_ID);
        }
    }

    IndexBuffer::IndexBuffer(IndexBuffer&& other) noexcept
        : m_ID(std::exchange(other.m_ID, 0)),
          m_Count(std::exchange(other.m_Count, 0)) {}

    IndexBuffer& IndexBuffer::operator=(IndexBuffer&& other) noexcept {
        if (this != &other) {
            if (m_ID != 0) glDeleteBuffers(1, &m_ID);
            m_ID = std::exchange(other.m_ID, 0);
            m_Count = std::exchange(other.m_Count, 0);
        }
        return *this;
    }

    void IndexBuffer::Bind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
    }

    void IndexBuffer::Unbind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

} // namespace glf
