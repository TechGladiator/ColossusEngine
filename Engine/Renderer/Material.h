#pragma once

#include <glm/vec4.hpp>

#include "Engine/Core/Base.h"

namespace Colossus
{
    class Shader;
    class Texture2D;

    // Minimal material with albedo color and optional albedo texture.
    class Material
    {
    public:
        void SetAlbedoColor(const glm::vec4& color) { m_AlbedoColor = color; }
        void SetAlbedoTexture(const Ref<Texture2D>& texture) { m_AlbedoTexture = texture; }

        void Bind(const Shader& shader) const;

    private:
        glm::vec4 m_AlbedoColor { 1.0f, 1.0f, 1.0f, 1.0f };
        Ref<Texture2D> m_AlbedoTexture;
    };
}
