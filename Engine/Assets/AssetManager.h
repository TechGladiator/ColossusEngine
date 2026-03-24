#pragma once

#include <filesystem>

namespace Colossus
{
    class AssetManager
    {
    public:
        static void SetAssetDirectory(const std::filesystem::path& assetDirectory);
        static const std::filesystem::path& GetAssetDirectory();
        static std::filesystem::path ToRelativeProjectPath(const std::filesystem::path& filepath);

    private:
        static std::filesystem::path s_AssetDirectory;
    };
}
