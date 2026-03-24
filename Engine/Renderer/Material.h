#pragma once

#include "Core/Base.h"
#include "Renderer/Texture.h"

#include <glm/glm.hpp>

namespace Colossus
{
    struct Material
    {
        glm::vec4 AlbedoColor {0.8f, 0.8f, 0.85f, 1.0f};
        Ref<Texture2D> AlbedoTexture;
    };
}
