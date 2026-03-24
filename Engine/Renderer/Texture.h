#pragma once

#include "Core/Base.h"

#include <cstdint>

namespace Colossus
{
    class Texture2D
    {
    public:
        Texture2D();
        ~Texture2D();

        void Bind(uint32_t slot = 0) const;
        uint32_t GetRendererID() const { return m_RendererID; }

        static Ref<Texture2D> CreateWhiteTexture();

    private:
        uint32_t m_RendererID = 0;
    };
}
