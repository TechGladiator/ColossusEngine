#include "Assets/AssetManager.h"

namespace Colossus
{
    std::filesystem::path AssetManager::s_AssetDirectory = "Sandbox/Assets";

    void AssetManager::SetAssetDirectory(const std::filesystem::path& assetDirectory)
    {
        s_AssetDirectory = assetDirectory;
    }

    const std::filesystem::path& AssetManager::GetAssetDirectory()
    {
        return s_AssetDirectory;
    }

    std::filesystem::path AssetManager::ToRelativeProjectPath(const std::filesystem::path& filepath)
    {
        if (filepath.empty())
        {
            return {};
        }

        if (filepath.string().find(s_AssetDirectory.string()) != std::string::npos)
        {
            return std::filesystem::relative(filepath, s_AssetDirectory.parent_path());
        }

        return filepath;
    }
}
