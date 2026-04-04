#pragma once

#include <filesystem>
#include <vector>

#include "Engine/Core/Base.h"

namespace Colossus
{
    // GPU 2D texture wrapper with helper loaders for project assets.
    class Texture2D
    {
    public:
        Texture2D(uint32_t width, uint32_t height, const void* data);
        ~Texture2D();

        void Bind(uint32_t slot = 0) const;

        uint32_t GetWidth() const { return m_Width; }
        uint32_t GetHeight() const { return m_Height; }

        static Ref<Texture2D> CreateCheckerboard();
        static Ref<Texture2D> LoadFromFile(const std::filesystem::path& path);

    private:
        static Ref<Texture2D> LoadPPM(const std::filesystem::path& path);
        static Ref<Texture2D> LoadWithWIC(const std::filesystem::path& path);

        uint32_t m_RendererId = 0;
        uint32_t m_Width = 0;
        uint32_t m_Height = 0;
    };
}
