#pragma once

#include <filesystem>

#include "Engine/Core/Base.h"

namespace Colossus
{
    class Mesh;

    class MeshImporter
    {
    public:
        static Ref<Mesh> ImportOBJ(const std::filesystem::path& path);
    };
}
