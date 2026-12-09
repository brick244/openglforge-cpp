#pragma once

#include <glad/glad.h>
#include <string_view>

namespace glf {

class Texture2D {
public:
    explicit Texture2D(std::string_view path, bool flipVertically = true);
    ~Texture2D();


    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;
    Texture2D(Texture2D&& other) noexcept;
    Texture2D& operator=(Texture2D&& other) noexcept;

    void Bind(unsigned int slot = 0) const;
    void Unbind() const;

    [[nodiscard]] unsigned int GetID() const { return m_ID; }
    [[nodiscard]] int GetWidth() const { return m_Width; }
    [[nodiscard]] int GetHeight() const { return m_Height; }

private:
    unsigned int m_ID = 0;
    int m_Width = 0;
    int m_Height = 0;
    int m_Channels = 0;
};

}
