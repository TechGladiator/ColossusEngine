#pragma once

#include <filesystem>

#include "Engine/Assets/AssetManager.h"

namespace Colossus::Editor
{
    class ContentBrowserPanel
    {
    public:
        void SetAssetRoot(const std::filesystem::path& assetRoot);
        void OnImGuiRender(AssetManager& assetManager, UUID& selectedAsset);

    private:
        std::filesystem::path m_AssetRoot;
        std::filesystem::path m_CurrentDirectory;
    };
}
