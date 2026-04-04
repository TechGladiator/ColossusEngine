#include "Engine/Assets/AssetManager.h"

#include <algorithm>
#include <cctype>

#include "Engine/Assets/MeshImporter.h"
#include "Engine/Core/Log.h"

namespace Colossus
{
    AssetManager::AssetManager(std::filesystem::path assetRoot)
        : m_AssetRoot(std::filesystem::weakly_canonical(std::move(assetRoot)))
    {
    }

    void AssetManager::ScanAssets()
    {
        m_Registry.clear();
        m_MeshCache.clear();
        m_TextureCache.clear();

        if (!std::filesystem::exists(m_AssetRoot))
        {
            return;
        }

        for (const auto& entry : std::filesystem::recursive_directory_iterator(m_AssetRoot))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }

            ImportAsset(entry.path());
        }
    }

    UUID AssetManager::ImportAsset(const std::filesystem::path& path)
    {
        const std::filesystem::path relativePath = NormalizeToAssetRoot(path);
        if (relativePath.empty())
        {
            return {};
        }

        const AssetType type = GetAssetTypeFromPath(relativePath);
        if (type == AssetType::None)
        {
            return {};
        }

        const UUID handle(HashPath(relativePath));
        AssetMetadata metadata;
        metadata.Handle = handle;
        metadata.Type = type;
        metadata.FilePath = relativePath;
        metadata.DisplayName = relativePath.filename().string();

        m_Registry[handle] = metadata;
        return handle;
    }

    const AssetMetadata* AssetManager::GetMetadata(UUID handle) const
    {
        const auto iterator = m_Registry.find(handle);
        return iterator != m_Registry.end() ? &iterator->second : nullptr;
    }

    UUID AssetManager::GetHandleForPath(const std::filesystem::path& path) const
    {
        const std::filesystem::path relativePath = NormalizeToAssetRoot(path);
        if (relativePath.empty())
        {
            return {};
        }

        return UUID(HashPath(relativePath));
    }

    Ref<Mesh> AssetManager::GetMesh(UUID handle)
    {
        if (handle.Value() == 0)
        {
            return nullptr;
        }

        if (const auto iterator = m_MeshCache.find(handle); iterator != m_MeshCache.end())
        {
            return iterator->second;
        }

        const AssetMetadata* metadata = GetMetadata(handle);
        if (metadata == nullptr || metadata->Type != AssetType::Mesh)
        {
            return nullptr;
        }

        Ref<Mesh> mesh = MeshImporter::ImportOBJ(m_AssetRoot / metadata->FilePath);
        if (mesh != nullptr)
        {
            m_MeshCache.emplace(handle, mesh);
        }
        return mesh;
    }

    Ref<Texture2D> AssetManager::GetTexture(UUID handle)
    {
        if (handle.Value() == 0)
        {
            return nullptr;
        }

        if (const auto iterator = m_TextureCache.find(handle); iterator != m_TextureCache.end())
        {
            return iterator->second;
        }

        const AssetMetadata* metadata = GetMetadata(handle);
        if (metadata == nullptr || metadata->Type != AssetType::Texture)
        {
            return nullptr;
        }

        Ref<Texture2D> texture = Texture2D::LoadFromFile(m_AssetRoot / metadata->FilePath);
        if (texture != nullptr)
        {
            m_TextureCache.emplace(handle, texture);
        }
        return texture;
    }

    AssetType AssetManager::GetAssetTypeFromPath(const std::filesystem::path& path)
    {
        std::string extension = path.extension().string();
        std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char character)
        {
            return static_cast<char>(std::tolower(character));
        });

        if (extension == ".colscene")
        {
            return AssetType::Scene;
        }

        if (extension == ".obj")
        {
            return AssetType::Mesh;
        }

        if (extension == ".png" || extension == ".jpg" || extension == ".jpeg" || extension == ".bmp" || extension == ".ppm")
        {
            return AssetType::Texture;
        }

        return AssetType::None;
    }

    const char* AssetManager::ToString(AssetType type)
    {
        switch (type)
        {
        case AssetType::Scene:
            return "Scene";
        case AssetType::Mesh:
            return "Mesh";
        case AssetType::Texture:
            return "Texture";
        default:
            return "Unknown";
        }
    }

    uint64_t AssetManager::HashPath(const std::filesystem::path& path)
    {
        constexpr uint64_t offset = 14695981039346656037ull;
        constexpr uint64_t prime = 1099511628211ull;

        uint64_t hash = offset;
        const std::string normalized = path.generic_string();
        for (const unsigned char character : normalized)
        {
            hash ^= character;
            hash *= prime;
        }

        return hash == 0 ? 1 : hash;
    }

    std::filesystem::path AssetManager::NormalizeToAssetRoot(const std::filesystem::path& path) const
    {
        std::error_code errorCode;
        std::filesystem::path canonicalPath = std::filesystem::weakly_canonical(path, errorCode);
        if (errorCode)
        {
            canonicalPath = std::filesystem::absolute(path);
        }

        std::filesystem::path relativePath = std::filesystem::relative(canonicalPath, m_AssetRoot, errorCode);
        if (errorCode || relativePath.empty() || relativePath.string().starts_with(".."))
        {
            if (path.is_relative())
            {
                relativePath = path.lexically_normal();
            }
            else
            {
                return {};
            }
        }

        return relativePath.lexically_normal();
    }
}
