#include "openglforge/Texture2D.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image/stb_image.h"
#include <iostream>
#include <utility>

namespace glf {

Texture2D::Texture2D(std::string_view path, bool flipVertically) {
    stbi_set_flip_vertically_on_load(flipVertically);
    unsigned char* data = stbi_load(path.data(), &m_Width, &m_Height, &m_Channels, 0);

    if (!data) {
        std::cerr << "[Texture2D] Error: " << path << '\n';
        return;
    }

    GLenum internalFormat = GL_RGB8;
    GLenum dataFormat = GL_RGB;

    if (m_Channels == 4) {
        internalFormat = GL_RGBA8;
        dataFormat = GL_RGBA;
    } else if (m_Channels == 3) {
        internalFormat = GL_RGB8;
        dataFormat = GL_RGB;
    } else if (m_Channels == 1) {
        internalFormat = GL_R8;
        dataFormat = GL_RED;
    }

    glGenTextures(1, &m_ID);
    glBindTexture(GL_TEXTURE_2D, m_ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Evita distorsioni se la larghezza dell'immagine non è multipla di 4
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, m_Width, m_Height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
}

Texture2D::~Texture2D() {
    if (m_ID != 0) {
        glDeleteTextures(1, &m_ID);
    }
}

Texture2D::Texture2D(Texture2D&& other) noexcept
    : m_ID(std::exchange(other.m_ID, 0)),
      m_Width(other.m_Width),
      m_Height(other.m_Height),
      m_Channels(other.m_Channels) {}

Texture2D& Texture2D::operator=(Texture2D&& other) noexcept {
    if (this != &other) {
        if (m_ID != 0) glDeleteTextures(1, &m_ID);
        m_ID = std::exchange(other.m_ID, 0);
        m_Width = other.m_Width;
        m_Height = other.m_Height;
        m_Channels = other.m_Channels;
    }
    return *this;
}

void Texture2D::Bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_ID);
}

void Texture2D::Unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

} // namespace glf
