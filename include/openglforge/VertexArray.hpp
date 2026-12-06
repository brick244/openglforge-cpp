#pragma once
#include <glad/glad.h>

namespace glf {

    class VertexArray {
    public:
        VertexArray();
        ~VertexArray();

        void Bind() const;
        void Unbind() const;


        void LinkAttrib(unsigned int layout, int numComponents, GLenum type, GLsizeiptr stride, const void* offset) const;

    private:
        unsigned int m_ID = 0;
    };

}
