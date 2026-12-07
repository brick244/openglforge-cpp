#pragma once
#include <cstddef>

namespace glf {

    class IndexBuffer {
    public:
        IndexBuffer(const void* data, std::size_t size);
        ~IndexBuffer();

        void Bind() const;
        void Unbind() const;
        void Use();
    private:
        unsigned int m_ID = 0;
    };

}
