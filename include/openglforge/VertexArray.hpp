#pragma once

#include <glad/glad.h>

namespace glf {

    class VertexArray {
    public:
        VertexArray();
        ~VertexArray();

        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;
        VertexArray(VertexArray&& other) noexcept;
        VertexArray& operator=(VertexArray&& other) noexcept;

        void Bind() const;
        void Unbind() const;
        void LinkAttrib(GLuint layout, GLint numComponents, GLenum type, GLsizei stride, const void* offset) const;

        [[nodiscard]] unsigned int GetID() const { return m_ID; }

    private:
        unsigned int m_ID = 0;
    };

} // namespace glf
