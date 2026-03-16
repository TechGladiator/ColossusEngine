#pragma once

#include <filesystem>

#include "Engine/Core/Base.h"

namespace Colossus
{
    class Scene;

    // YAML serializer/deserializer for Scene save/load workflows.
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
