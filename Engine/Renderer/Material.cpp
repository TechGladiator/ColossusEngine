#include "Engine/Renderer/Material.h"

#include "Engine/Renderer/Shader.h"
#include "Engine/Renderer/Texture2D.h"

namespace Colossus
{
    void Material::Bind(const Shader& shader) const
    {
        shader.SetFloat4("u_AlbedoColor", m_AlbedoColor);
        shader.SetInt("u_UseTexture", m_AlbedoTexture != nullptr ? 1 : 0);

        if (m_AlbedoTexture != nullptr)
        {
            m_AlbedoTexture->Bind(0);
            shader.SetInt("u_AlbedoTexture", 0);
        }
    }
}
