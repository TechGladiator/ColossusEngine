#pragma once

#include <glm/vec2.hpp>

namespace Colossus
{
    // Static polling helpers for keyboard and mouse state.
    class Input
    {
    public:
        static bool IsKeyPressed(int keyCode);
        static bool IsMouseButtonPressed(int button);
        static glm::vec2 GetMousePosition();
    };
}
