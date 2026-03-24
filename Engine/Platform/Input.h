#pragma once

#include <utility>

namespace Colossus
{
    class Input
    {
    public:
        static bool IsKeyPressed(int keyCode);
        static bool IsMouseButtonPressed(int button);
        static std::pair<float, float> GetMousePosition();
        static float GetMouseX();
        static float GetMouseY();
    };
}
