#include "Engine/Platform/Input.h"

#include <GLFW/glfw3.h>

#include "Engine/Core/Application.h"

namespace Colossus
{
    bool Input::IsKeyPressed(int keyCode)
    {
        auto* window = Application::Get().GetWindow().GetNativeWindow();
        return glfwGetKey(window, keyCode) == GLFW_PRESS;
    }

    bool Input::IsMouseButtonPressed(int button)
    {
        auto* window = Application::Get().GetWindow().GetNativeWindow();
        return glfwGetMouseButton(window, button) == GLFW_PRESS;
    }

    glm::vec2 Input::GetMousePosition()
    {
        auto* window = Application::Get().GetWindow().GetNativeWindow();
        double x = 0.0;
        double y = 0.0;
        glfwGetCursorPos(window, &x, &y);
        return { static_cast<float>(x), static_cast<float>(y) };
    }
}
