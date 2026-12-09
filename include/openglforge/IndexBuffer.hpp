#pragma once

#include <glad/glad.h>

namespace glf {

    class IndexBuffer {
    public:
        IndexBuffer(const unsigned int* indices, GLsizei count, GLenum usage = GL_STATIC_DRAW);
        ~IndexBuffer();

        IndexBuffer(const IndexBuffer&) = delete;
        IndexBuffer& operator=(const IndexBuffer&) = delete;
        IndexBuffer(IndexBuffer&& other) noexcept;
        IndexBuffer& operator=(IndexBuffer&& other) noexcept;

        void Bind() const;
        void Unbind() const;

        [[nodiscard]] GLsizei GetCount() const { return m_Count; }
        [[nodiscard]] unsigned int GetID() const { return m_ID; }

    private:
        unsigned int m_ID = 0;
        GLsizei m_Count = 0;
    };

} // namespace glf
