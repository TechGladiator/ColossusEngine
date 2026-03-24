#pragma once

#include <glm/glm.hpp>

namespace Colossus
{
    class EditorCamera;
    class Scene;

    class SceneRenderer
    {
    public:
        static void Initialize();
        static void Shutdown();

        static void RenderEditorScene(Scene& scene, const EditorCamera& camera);
        static void RenderRuntimeScene(Scene& scene, const glm::mat4& projection, const glm::mat4& view, const glm::vec3& cameraPosition);
    };
}
