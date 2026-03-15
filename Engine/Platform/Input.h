#pragma once

#include <glm/vec2.hpp>

namespace Colossus
{
    class Input
    {
    public:
        static bool IsKeyPressed(int keyCode);
        static bool IsMouseButtonPressed(int button);
        static glm::vec2 GetMousePosition();
    };
}
