#pragma once

#include <filesystem>

#include "Engine/Core/Base.h"

namespace Colossus
{
    class Mesh;

    // Utility for importing static meshes from simple OBJ files.
    class MeshImporter
    {
    public:
        static Ref<Mesh> ImportOBJ(const std::filesystem::path& path);
    };
}
