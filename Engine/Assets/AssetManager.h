#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

#include "Engine/Core/Base.h"
#include "Engine/Renderer/Mesh.h"
#include "Engine/Renderer/Texture2D.h"
#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    enum class AssetType
    {
        None = 0,
        Scene,
        Mesh,
        Texture
    };

    // Metadata tracked for each discovered asset in the project registry.
    struct AssetMetadata
    {
        UUID Handle {};
        AssetType Type = AssetType::None;
        std::filesystem::path FilePath;
        std::string DisplayName;
    };

    // Discovers files under the asset root and provides lazy-loaded mesh/texture access.
    class AssetManager
    {
    public:
        explicit AssetManager(std::filesystem::path assetRoot);

        // Rebuilds the in-memory registry from disk.
        void ScanAssets();
        // Registers a single file and returns its stable UUID handle.
        UUID ImportAsset(const std::filesystem::path& path);

        const std::filesystem::path& GetAssetRoot() const { return m_AssetRoot; }
        const std::unordered_map<UUID, AssetMetadata>& GetRegistry() const { return m_Registry; }
        const AssetMetadata* GetMetadata(UUID handle) const;
        UUID GetHandleForPath(const std::filesystem::path& path) const;

        // Returns cached mesh data or loads it on first request.
        Ref<Mesh> GetMesh(UUID handle);
        // Returns cached texture data or loads it on first request.
        Ref<Texture2D> GetTexture(UUID handle);

        static AssetType GetAssetTypeFromPath(const std::filesystem::path& path);
        static const char* ToString(AssetType type);

    private:
        // Creates deterministic handles so moved projects preserve references.
        static uint64_t HashPath(const std::filesystem::path& path);

        // Converts an absolute/relative path into a path inside the configured asset root.
        std::filesystem::path NormalizeToAssetRoot(const std::filesystem::path& path) const;

        std::filesystem::path m_AssetRoot;
        std::unordered_map<UUID, AssetMetadata> m_Registry;
        std::unordered_map<UUID, Ref<Mesh>> m_MeshCache;
        std::unordered_map<UUID, Ref<Texture2D>> m_TextureCache;
    };
}
