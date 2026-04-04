#include "Engine/Renderer/Framebuffer.h"

#include <stdexcept>

#include <glad/glad.h>

namespace Colossus
{
    Framebuffer::Framebuffer(const FramebufferSpecification& specification)
        : m_Specification(specification)
    {
        Invalidate();
    }

    Framebuffer::~Framebuffer()
    {
        glDeleteTextures(1, &m_ColorAttachment);
        glDeleteTextures(1, &m_DepthAttachment);
        glDeleteFramebuffers(1, &m_RendererId);
    }

    void Framebuffer::Bind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_RendererId);
        glViewport(0, 0, static_cast<GLsizei>(m_Specification.Width), static_cast<GLsizei>(m_Specification.Height));
    }

    void Framebuffer::Unbind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void Framebuffer::Resize(uint32_t width, uint32_t height)
    {
        if (width == 0 || height == 0)
        {
            return;
        }

        m_Specification.Width = width;
        m_Specification.Height = height;
        Invalidate();
    }

    void Framebuffer::Invalidate()
    {
        if (m_RendererId != 0)
        {
            glDeleteFramebuffers(1, &m_RendererId);
            glDeleteTextures(1, &m_ColorAttachment);
            glDeleteTextures(1, &m_DepthAttachment);
        }

        glCreateFramebuffers(1, &m_RendererId);
        glBindFramebuffer(GL_FRAMEBUFFER, m_RendererId);

        glCreateTextures(GL_TEXTURE_2D, 1, &m_ColorAttachment);
        glTextureStorage2D(m_ColorAttachment, 1, GL_RGBA8, static_cast<GLsizei>(m_Specification.Width), static_cast<GLsizei>(m_Specification.Height));
        glTextureParameteri(m_ColorAttachment, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(m_ColorAttachment, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glNamedFramebufferTexture(m_RendererId, GL_COLOR_ATTACHMENT0, m_ColorAttachment, 0);

        glCreateTextures(GL_TEXTURE_2D, 1, &m_DepthAttachment);
        glTextureStorage2D(m_DepthAttachment, 1, GL_DEPTH24_STENCIL8, static_cast<GLsizei>(m_Specification.Width), static_cast<GLsizei>(m_Specification.Height));
        glNamedFramebufferTexture(m_RendererId, GL_DEPTH_STENCIL_ATTACHMENT, m_DepthAttachment, 0);

        if (glCheckNamedFramebufferStatus(m_RendererId, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            throw std::runtime_error("Framebuffer is incomplete.");
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_RendererId);
    }
}
