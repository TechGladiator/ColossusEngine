#pragma once

#include <filesystem>

#include "Engine/Core/Base.h"

namespace Colossus
{
    class Scene;

    class SceneSerializer
    {
    public:
        explicit SceneSerializer(const Ref<Scene>& scene);

        bool Serialize(const std::filesystem::path& path) const;
        bool Deserialize(const std::filesystem::path& path) const;

    private:
        Ref<Scene> m_Scene;
    };
}
