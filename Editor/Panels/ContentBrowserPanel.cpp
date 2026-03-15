#include "Editor/Panels/ContentBrowserPanel.h"

#include <algorithm>
#include <vector>

#include <imgui.h>

namespace Colossus::Editor
{
    void ContentBrowserPanel::SetAssetRoot(const std::filesystem::path& assetRoot)
    {
        m_AssetRoot = assetRoot;
        m_CurrentDirectory = assetRoot;
    }

    void ContentBrowserPanel::OnImGuiRender(AssetManager& assetManager, UUID& selectedAsset)
    {
        ImGui::Begin("Content Browser");

        if (ImGui::Button("Refresh"))
        {
            assetManager.ScanAssets();
        }

        if (m_CurrentDirectory != m_AssetRoot)
        {
            ImGui::SameLine();
            if (ImGui::Button("Up"))
            {
                m_CurrentDirectory = m_CurrentDirectory.parent_path();
            }
        }

        ImGui::Separator();
        ImGui::TextUnformatted(m_CurrentDirectory.lexically_relative(m_AssetRoot).empty() ? "Assets" : m_CurrentDirectory.lexically_relative(m_AssetRoot).string().c_str());

        std::vector<std::filesystem::directory_entry> entries;
        for (const auto& entry : std::filesystem::directory_iterator(m_CurrentDirectory))
        {
            entries.push_back(entry);
        }

        std::sort(entries.begin(), entries.end(), [](const auto& left, const auto& right)
        {
            if (left.is_directory() != right.is_directory())
            {
                return left.is_directory();
            }

            return left.path().filename().string() < right.path().filename().string();
        });

        for (const auto& entry : entries)
        {
            const bool isDirectory = entry.is_directory();
            const std::string label = isDirectory ? "[Dir] " + entry.path().filename().string() : entry.path().filename().string();
            bool isSelected = false;

            if (!isDirectory)
            {
                isSelected = selectedAsset == assetManager.GetHandleForPath(entry.path());
            }

            if (ImGui::Selectable(label.c_str(), isSelected))
            {
                if (isDirectory)
                {
                    m_CurrentDirectory = entry.path();
                }
                else
                {
                    const UUID handle = assetManager.ImportAsset(entry.path());
                    if (handle.Value() != 0)
                    {
                        selectedAsset = handle;
                    }
                }
            }
        }

        if (selectedAsset.Value() != 0)
        {
            if (const AssetMetadata* metadata = assetManager.GetMetadata(selectedAsset))
            {
                ImGui::Separator();
                ImGui::Text("Selected: %s", metadata->DisplayName.c_str());
                ImGui::Text("Type: %s", AssetManager::ToString(metadata->Type));
            }
        }

        ImGui::End();
    }
}
