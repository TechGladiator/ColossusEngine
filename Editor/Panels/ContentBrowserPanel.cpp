#include "Editor/Panels/ContentBrowserPanel.h"

#include "Assets/AssetManager.h"

#include <imgui.h>

#include <algorithm>
#include <vector>

namespace Colossus
{
    ContentBrowserPanel::ContentBrowserPanel()
        : m_BaseDirectory(AssetManager::GetAssetDirectory()), m_CurrentDirectory(m_BaseDirectory)
    {
    }

    void ContentBrowserPanel::OnImGuiRender()
    {
        ImGui::Begin("Content Browser");

        if (!std::filesystem::exists(m_BaseDirectory))
        {
            ImGui::TextUnformatted("Asset directory not found.");
            ImGui::End();
            return;
        }

        if (m_CurrentDirectory != m_BaseDirectory)
        {
            if (ImGui::Button("<-"))
            {
                m_CurrentDirectory = m_CurrentDirectory.parent_path();
            }
            ImGui::SameLine();
        }

        ImGui::TextUnformatted(m_CurrentDirectory.string().c_str());
        ImGui::Separator();

        std::vector<std::filesystem::directory_entry> entries;
        for (const auto& entry : std::filesystem::directory_iterator(m_CurrentDirectory))
        {
            entries.push_back(entry);
        }

        std::sort(entries.begin(), entries.end(), [](const auto& left, const auto& right)
        {
            if (left.is_directory() != right.is_directory())
            {
                return left.is_directory() > right.is_directory();
            }

            return left.path().filename().string() < right.path().filename().string();
        });

        for (const auto& entry : entries)
        {
            const std::string label = entry.is_directory()
                ? "[DIR] " + entry.path().filename().string()
                : entry.path().filename().string();

            if (ImGui::Selectable(label.c_str(), false) && entry.is_directory())
            {
                m_CurrentDirectory /= entry.path().filename();
            }
        }

        ImGui::End();
    }
}
