#include "Editor/Panels/ConsolePanel.h"

#include "Core/Log.h"

#include <imgui.h>

namespace Colossus
{
    void ConsolePanel::OnImGuiRender()
    {
        ImGui::Begin("Console");

        if (ImGui::Button("Clear"))
        {
            Log::Clear();
        }

        ImGui::SameLine();
        ImGui::Checkbox("Auto Scroll", &m_AutoScroll);
        ImGui::Separator();

        for (const auto& message : Log::GetMessages())
        {
            ImVec4 color = {0.85f, 0.85f, 0.88f, 1.0f};
            switch (message.Level)
            {
            case LogLevel::Trace: color = {0.70f, 0.70f, 0.75f, 1.0f}; break;
            case LogLevel::Info: color = {0.82f, 0.86f, 0.92f, 1.0f}; break;
            case LogLevel::Warn: color = {0.95f, 0.77f, 0.25f, 1.0f}; break;
            case LogLevel::Error: color = {0.93f, 0.33f, 0.33f, 1.0f}; break;
            }

            ImGui::PushStyleColor(ImGuiCol_Text, color);
            ImGui::TextWrapped("[%s][%s] %s", message.Timestamp.c_str(), message.Category.c_str(), message.Message.c_str());
            ImGui::PopStyleColor();
        }

        if (m_AutoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
        {
            ImGui::SetScrollHereY(1.0f);
        }

        ImGui::End();
    }
}
