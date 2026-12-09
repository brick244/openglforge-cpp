#include "openglforge/VertexBuffer.hpp"
#include <utility>

namespace glf {

    VertexBuffer::VertexBuffer(const void* data, GLsizeiptr size, GLenum usage) {
        glGenBuffers(1, &m_ID);
        glBindBuffer(GL_ARRAY_BUFFER, m_ID);
        glBufferData(GL_ARRAY_BUFFER, size, data, usage);
    }

    VertexBuffer::~VertexBuffer() {
        if (m_ID != 0) {
            glDeleteBuffers(1, &m_ID);
        }
    }

    VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept
        : m_ID(std::exchange(other.m_ID, 0)) {}

    VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept {
        if (this != &other) {
            if (m_ID != 0) glDeleteBuffers(1, &m_ID);
            m_ID = std::exchange(other.m_ID, 0);
        }
        return *this;
    }

    void VertexBuffer::Bind() const {
        glBindBuffer(GL_ARRAY_BUFFER, m_ID);
    }

    void VertexBuffer::Unbind() const {
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

} // namespace glf
