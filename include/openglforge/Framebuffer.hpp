#pragma once

#include "glad/glad.h"
#include <cstdint>

namespace glf {

    class Framebuffer {
    public:
        Framebuffer(uint32_t width, uint32_t height);
        ~Framebuffer();

        Framebuffer(const Framebuffer&) = delete;
        Framebuffer& operator=(const Framebuffer&) = delete;

        Framebuffer(Framebuffer&& other) noexcept;
        Framebuffer& operator=(Framebuffer&& other) noexcept;

        void Bind() const;
        void Unbind() const;

        void Resize(uint32_t width, uint32_t height);

        [[nodiscard]] GLuint GetColorAttachmentID() const { return m_ColorAttachment; }
        [[nodiscard]] uint32_t GetWidth() const { return m_Width; }
        [[nodiscard]] uint32_t GetHeight() const { return m_Height; }

    private:
        void Invalidate();
        void Cleanup();

    private:
        GLuint m_RendererID = 0;
        GLuint m_ColorAttachment = 0;
        GLuint m_DepthStencilAttachment = 0;

        uint32_t m_Width = 0;
        uint32_t m_Height = 0;
    };

}
