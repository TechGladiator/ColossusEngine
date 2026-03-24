#include "Editor/Panels/ContentBrowserPanel.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

#include <imgui.h>

namespace Colossus::Editor
{
    namespace
    {
        constexpr const char* AssetPayloadType = "COLOSSUS_ASSET_HANDLE";

        std::string ToLower(std::string value)
        {
            std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            });
            return value;
        }

        const char* AssetTypePrefix(AssetType type)
        {
            switch (type)
            {
            case AssetType::Scene:
                return "[Scene] ";
            case AssetType::Mesh:
                return "[Mesh] ";
            case AssetType::Texture:
                return "[Tex] ";
            case AssetType::None:
            default:
                return "";
            }
        }
    }

    void ContentBrowserPanel::SetAssetRoot(const std::filesystem::path& assetRoot)
    {
        m_AssetRoot = assetRoot;
        m_CurrentDirectory = assetRoot;
    }

    ContentBrowserResult ContentBrowserPanel::OnImGuiRender(AssetManager& assetManager, UUID& selectedAsset)
    {
        ContentBrowserResult result;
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

        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##ContentFilter", "Filter assets", m_FilterBuffer, sizeof(m_FilterBuffer));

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

        const std::string filter = ToLower(m_FilterBuffer);
        for (const auto& entry : entries)
        {
            const bool isDirectory = entry.is_directory();
            const std::string fileName = entry.path().filename().string();
            if (!filter.empty() && ToLower(fileName).find(filter) == std::string::npos)
            {
                continue;
            }

            const AssetType assetType = isDirectory ? AssetType::None : AssetManager::GetAssetTypeFromPath(entry.path());
            const std::string label = isDirectory ? "[Dir] " + entry.path().filename().string() : std::string(AssetTypePrefix(assetType)) + entry.path().filename().string();
            const UUID handle = isDirectory ? UUID {} : assetManager.ImportAsset(entry.path());
            const bool isSelected = !isDirectory && selectedAsset == handle;

            const bool activated = ImGui::Selectable(label.c_str(), isSelected, ImGuiSelectableFlags_AllowDoubleClick);
            if (!isDirectory && handle.Value() != 0 && ImGui::BeginDragDropSource())
            {
                const uint64_t rawHandle = handle.Value();
                ImGui::SetDragDropPayload(AssetPayloadType, &rawHandle, sizeof(rawHandle));
                ImGui::Text("%s", entry.path().filename().string().c_str());
                ImGui::TextDisabled("%s", AssetManager::ToString(assetType));
                ImGui::EndDragDropSource();
            }
            if (isDirectory)
            {
                if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                {
                    m_CurrentDirectory = entry.path();
                }
            }
            else if (activated)
            {
                if (handle.Value() != 0)
                {
                    selectedAsset = handle;
                }

                if (assetType == AssetType::Scene && ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                {
                    result.SceneToOpen = entry.path();
                }
            }
        }

        if (selectedAsset.Value() != 0)
        {
            if (const AssetMetadata* metadata = assetManager.GetMetadata(selectedAsset))
            {
                ImGui::Separator();
                ImGui::Text("Selected: %s", metadata->DisplayName.c_str());
                ImGui::Text("Path: %s", metadata->FilePath.generic_string().c_str());
                ImGui::Text("Type: %s", AssetManager::ToString(metadata->Type));
            }
        }

        ImGui::End();
        return result;
    }
}
