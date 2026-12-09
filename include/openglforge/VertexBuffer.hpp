#pragma once

#include <glad/glad.h>
#include <cstddef>

namespace glf {

    class VertexBuffer {
    public:
        VertexBuffer(const void* data, GLsizeiptr size, GLenum usage = GL_STATIC_DRAW);
        ~VertexBuffer();

        VertexBuffer(const VertexBuffer&) = delete;
        VertexBuffer& operator=(const VertexBuffer&) = delete;
        VertexBuffer(VertexBuffer&& other) noexcept;
        VertexBuffer& operator=(VertexBuffer&& other) noexcept;

        void Bind() const;
        void Unbind() const;

        [[nodiscard]] unsigned int GetID() const { return m_ID; }

    private:
        unsigned int m_ID = 0;
    };

} // namespace glf
