#include "Engine/Renderer/Texture2D.h"

#include <fstream>
#include <string>
#include <vector>

#if defined(_WIN32)
#include <Windows.h>
#include <wincodec.h>
#endif

#include <glad/glad.h>

#include "Engine/Core/Log.h"

namespace Colossus
{
    Texture2D::Texture2D(uint32_t width, uint32_t height, const void* data)
        : m_Width(width), m_Height(height)
    {
        glCreateTextures(GL_TEXTURE_2D, 1, &m_RendererId);
        glTextureStorage2D(m_RendererId, 1, GL_RGBA8, static_cast<GLsizei>(width), static_cast<GLsizei>(height));
        glTextureParameteri(m_RendererId, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTextureParameteri(m_RendererId, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(m_RendererId, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(m_RendererId, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTextureSubImage2D(m_RendererId, 0, 0, 0, static_cast<GLsizei>(width), static_cast<GLsizei>(height), GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateTextureMipmap(m_RendererId);
    }

    Texture2D::~Texture2D()
    {
        glDeleteTextures(1, &m_RendererId);
    }

    void Texture2D::Bind(uint32_t slot) const
    {
        glBindTextureUnit(slot, m_RendererId);
    }

    Ref<Texture2D> Texture2D::CreateCheckerboard()
    {
        constexpr uint32_t size = 2;
        constexpr uint8_t pixels[size * size * 4] = {
            255, 255, 255, 255, 30, 30, 30, 255,
            30, 30, 30, 255, 255, 255, 255, 255
        };

        return CreateRef<Texture2D>(size, size, pixels);
    }

    Ref<Texture2D> Texture2D::LoadFromFile(const std::filesystem::path& path)
    {
        std::string extension = path.extension().string();
        for (char& character : extension)
        {
            character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
        }

        if (extension == ".ppm")
        {
            return LoadPPM(path);
        }

        return LoadWithWIC(path);
    }

    Ref<Texture2D> Texture2D::LoadPPM(const std::filesystem::path& path)
    {
        std::ifstream stream(path);
        if (!stream.is_open())
        {
            COLOSSUS_ERROR("Failed to open PPM texture: " + path.string());
            return nullptr;
        }

        std::string magic;
        stream >> magic;
        if (magic != "P3")
        {
            COLOSSUS_ERROR("Unsupported PPM format, expected P3: " + path.string());
            return nullptr;
        }

        uint32_t width = 0;
        uint32_t height = 0;
        int maxValue = 255;
        stream >> width >> height >> maxValue;

        std::vector<uint8_t> pixels(width * height * 4, 255);
        for (uint32_t i = 0; i < width * height; ++i)
        {
            int r = 0;
            int g = 0;
            int b = 0;
            stream >> r >> g >> b;
            pixels[i * 4 + 0] = static_cast<uint8_t>(r);
            pixels[i * 4 + 1] = static_cast<uint8_t>(g);
            pixels[i * 4 + 2] = static_cast<uint8_t>(b);
        }

        return CreateRef<Texture2D>(width, height, pixels.data());
    }

    Ref<Texture2D> Texture2D::LoadWithWIC(const std::filesystem::path& path)
    {
#if defined(_WIN32)
        HRESULT result = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (FAILED(result) && result != RPC_E_CHANGED_MODE)
        {
            COLOSSUS_ERROR("Failed to initialize COM for texture loading.");
            return nullptr;
        }

        IWICImagingFactory* factory = nullptr;
        result = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));
        if (FAILED(result))
        {
            COLOSSUS_ERROR("Failed to create WIC factory.");
            return nullptr;
        }

        IWICBitmapDecoder* decoder = nullptr;
        std::wstring widePath = path.wstring();
        result = factory->CreateDecoderFromFilename(widePath.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder);
        if (FAILED(result))
        {
            factory->Release();
            COLOSSUS_ERROR("Failed to open texture file: " + path.string());
            return nullptr;
        }

        IWICBitmapFrameDecode* frame = nullptr;
        decoder->GetFrame(0, &frame);

        IWICFormatConverter* converter = nullptr;
        factory->CreateFormatConverter(&converter);
        converter->Initialize(frame, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0.0f, WICBitmapPaletteTypeCustom);

        UINT width = 0;
        UINT height = 0;
        converter->GetSize(&width, &height);

        std::vector<uint8_t> pixels(static_cast<size_t>(width) * static_cast<size_t>(height) * 4);
        converter->CopyPixels(nullptr, width * 4, static_cast<UINT>(pixels.size()), pixels.data());

        converter->Release();
        frame->Release();
        decoder->Release();
        factory->Release();

        return CreateRef<Texture2D>(width, height, pixels.data());
#else
        COLOSSUS_ERROR("Texture formats other than .ppm are only supported on Windows in the current build: " + path.string());
        return nullptr;
#endif
    }
}
