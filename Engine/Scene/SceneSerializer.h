#pragma once

#include "Core/Base.h"

#include <filesystem>

namespace Colossus
{
    class Scene;

    class SceneSerializer
    {
    public:
        explicit SceneSerializer(const Ref<Scene>& scene);

        bool Serialize(const std::filesystem::path& filepath) const;
        bool Deserialize(const std::filesystem::path& filepath) const;

    private:
        Ref<Scene> m_Scene;
    };
}
