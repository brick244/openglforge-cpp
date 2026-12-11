#include "openglforge/Framebuffer.hpp"
#include <utility>
#include <iostream>

namespace glf {

    Framebuffer::Framebuffer(uint32_t width, uint32_t height)
        : m_Width(width), m_Height(height) {
        Invalidate();
    }

    Framebuffer::~Framebuffer() {
        Cleanup();
    }

    Framebuffer::Framebuffer(Framebuffer&& other) noexcept
        : m_RendererID(std::exchange(other.m_RendererID, 0)),
          m_ColorAttachment(std::exchange(other.m_ColorAttachment, 0)),
          m_DepthStencilAttachment(std::exchange(other.m_DepthStencilAttachment, 0)),
          m_Width(std::exchange(other.m_Width, 0)),
          m_Height(std::exchange(other.m_Height, 0)) {}

    Framebuffer& Framebuffer::operator=(Framebuffer&& other) noexcept {
        if (this != &other) {
            Cleanup();
            m_RendererID = std::exchange(other.m_RendererID, 0);
            m_ColorAttachment = std::exchange(other.m_ColorAttachment, 0);
            m_DepthStencilAttachment = std::exchange(other.m_DepthStencilAttachment, 0);
            m_Width = std::exchange(other.m_Width, 0);
            m_Height = std::exchange(other.m_Height, 0);
        }
        return *this;
    }

    void Framebuffer::Cleanup() {
        if (m_RendererID != 0) {
            glDeleteFramebuffers(1, &m_RendererID);
            glDeleteTextures(1, &m_ColorAttachment);
            glDeleteRenderbuffers(1, &m_DepthStencilAttachment);

            m_RendererID = 0;
            m_ColorAttachment = 0;
            m_DepthStencilAttachment = 0;
        }
    }

    void Framebuffer::Invalidate() {
        if (m_RendererID != 0) {
            Cleanup();
        }

        glGenFramebuffers(1, &m_RendererID);
        glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);

        glGenTextures(1, &m_ColorAttachment);
        glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ColorAttachment, 0);

        glGenRenderbuffers(1, &m_DepthStencilAttachment);
        glBindRenderbuffer(GL_RENDERBUFFER, m_DepthStencilAttachment);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_Width, m_Height);

        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_DepthStencilAttachment);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "[OpenGLForge Error] Framebuffer is incomplete!\n";
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void Framebuffer::Bind() const {
        glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);
        glViewport(0, 0, m_Width, m_Height);
    }

    void Framebuffer::Unbind() const {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void Framebuffer::Resize(uint32_t width, uint32_t height) {
        if (width == 0 || height == 0) {
            return;
        }
        if (m_Width == width && m_Height == height) {
            return;
        }

        m_Width = width;
        m_Height = height;
        Invalidate();
    }

}
