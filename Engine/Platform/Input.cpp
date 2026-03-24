#include "Platform/Input.h"

#include "Core/Application.h"
#include "Platform/Window.h"

#include <GLFW/glfw3.h>

namespace Colossus
{
    bool Input::IsKeyPressed(int keyCode)
    {
        auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
        const int state = glfwGetKey(window, keyCode);
        return state == GLFW_PRESS || state == GLFW_REPEAT;
    }

    bool Input::IsMouseButtonPressed(int button)
    {
        auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
        const int state = glfwGetMouseButton(window, button);
        return state == GLFW_PRESS;
    }

    std::pair<float, float> Input::GetMousePosition()
    {
        auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
        double xPosition = 0.0;
        double yPosition = 0.0;
        glfwGetCursorPos(window, &xPosition, &yPosition);
        return {static_cast<float>(xPosition), static_cast<float>(yPosition)};
    }

    float Input::GetMouseX()
    {
        return GetMousePosition().first;
    }

    float Input::GetMouseY()
    {
        return GetMousePosition().second;
    }
}
