#pragma once
#include <cstddef>

namespace glf {

    class VertexBuffer {
    public:
        VertexBuffer(const void* data, std::size_t size);
        ~VertexBuffer();

        void Bind() const;
        void Unbind() const;

    private:
        unsigned int m_ID = 0;
    };

}
