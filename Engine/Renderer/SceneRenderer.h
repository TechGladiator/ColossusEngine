#pragma once

#include <glm/glm.hpp>

#include "Engine/Assets/AssetManager.h"
#include "Engine/Core/Base.h"

namespace Colossus
{
    class EditorCamera;
    class Mesh;
    class Scene;
    class Shader;

    // High-level renderer that draws scenes and editor grid primitives.
    class SceneRenderer
    {
    public:
        SceneRenderer();

        void RenderScene(const Scene& scene, AssetManager& assetManager, const glm::mat4& viewProjection, const glm::vec3& cameraPosition);
        void RenderGrid(const glm::mat4& viewProjection);

    private:
        Ref<class Texture2D> m_FallbackTexture;
        Ref<Shader> m_LitShader;
        Ref<Shader> m_GridShader;
        Ref<Mesh> m_CubeMesh;
        Ref<Mesh> m_PlaneMesh;
        Ref<Mesh> m_SphereMesh;
    };
}
