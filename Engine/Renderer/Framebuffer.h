#pragma once

#include <cstdint>

namespace Colossus
{
    // Describes framebuffer dimensions used for off-screen rendering.
    struct FramebufferSpecification
    {
        uint32_t Width = 1600;
        uint32_t Height = 900;
    };

    // OpenGL framebuffer wrapper with color/depth attachments.
    class Framebuffer
    {
    public:
        explicit Framebuffer(const FramebufferSpecification& specification);
        ~Framebuffer();

        void Bind() const;
        void Unbind() const;
        void Resize(uint32_t width, uint32_t height);

        uint32_t GetColorAttachmentRendererId() const { return m_ColorAttachment; }
        const FramebufferSpecification& GetSpecification() const { return m_Specification; }

    private:
        void Invalidate();

        FramebufferSpecification m_Specification;
        uint32_t m_RendererId = 0;
        uint32_t m_ColorAttachment = 0;
        uint32_t m_DepthAttachment = 0;
    };
}
