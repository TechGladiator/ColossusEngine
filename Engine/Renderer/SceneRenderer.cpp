#include "Renderer/SceneRenderer.h"

#include "Renderer/EditorCamera.h"
#include "Renderer/Mesh.h"
#include "Renderer/Shader.h"
#include "Scene/Components.h"
#include "Scene/Entity.h"
#include "Scene/Scene.h"

#include <glad/glad.h>

#include <glm/gtc/type_ptr.hpp>

#include <vector>

namespace Colossus
{
    namespace
    {
        Ref<Shader> s_MeshShader;
        Ref<Shader> s_GridShader;
        Ref<Mesh> s_CubeMesh;
        uint32_t s_GridVertexArray = 0;
        uint32_t s_GridVertexBuffer = 0;
        uint32_t s_GridVertexCount = 0;
        bool s_Initialized = false;

        void CreateGrid()
        {
            std::vector<glm::vec3> vertices;
            constexpr int halfSize = 20;
            for (int i = -halfSize; i <= halfSize; ++i)
            {
                vertices.emplace_back(static_cast<float>(i), 0.0f, static_cast<float>(-halfSize));
                vertices.emplace_back(static_cast<float>(i), 0.0f, static_cast<float>(halfSize));
                vertices.emplace_back(static_cast<float>(-halfSize), 0.0f, static_cast<float>(i));
                vertices.emplace_back(static_cast<float>(halfSize), 0.0f, static_cast<float>(i));
            }

            s_GridVertexCount = static_cast<uint32_t>(vertices.size());
            glCreateVertexArrays(1, &s_GridVertexArray);
            glCreateBuffers(1, &s_GridVertexBuffer);
            glNamedBufferData(s_GridVertexBuffer, static_cast<GLsizeiptr>(vertices.size() * sizeof(glm::vec3)), vertices.data(), GL_STATIC_DRAW);
            glVertexArrayVertexBuffer(s_GridVertexArray, 0, s_GridVertexBuffer, 0, sizeof(glm::vec3));
            glEnableVertexArrayAttrib(s_GridVertexArray, 0);
            glVertexArrayAttribFormat(s_GridVertexArray, 0, 3, GL_FLOAT, GL_FALSE, 0);
            glVertexArrayAttribBinding(s_GridVertexArray, 0, 0);
        }

        void DrawScene(Scene& scene, const glm::mat4& projection, const glm::mat4& view, const glm::vec3& cameraPosition)
        {
            glm::vec3 lightDirection {-0.4f, -1.0f, -0.2f};
            glm::vec3 lightColor {1.0f, 0.98f, 0.92f};
            float lightIntensity = 1.0f;

            auto lightView = scene.Registry().view<LightComponent>();
            if (!lightView.empty())
            {
                const auto entity = *lightView.begin();
                const auto& light = lightView.get<LightComponent>(entity);
                lightDirection = glm::normalize(light.Direction);
                lightColor = light.Color;
                lightIntensity = light.Intensity;
            }

            s_MeshShader->Bind();
            s_MeshShader->SetMat4("u_Projection", projection);
            s_MeshShader->SetMat4("u_View", view);
            s_MeshShader->SetVec3("u_CameraPosition", cameraPosition);
            s_MeshShader->SetVec3("u_Light.Direction", lightDirection);
            s_MeshShader->SetVec3("u_Light.Color", lightColor);
            s_MeshShader->SetFloat("u_Light.Intensity", lightIntensity);

            auto group = scene.Registry().view<TransformComponent, MeshRendererComponent>();
            for (auto entityHandle : group)
            {
                const auto& transform = group.get<TransformComponent>(entityHandle);
                const auto& meshRenderer = group.get<MeshRendererComponent>(entityHandle);
                if (!meshRenderer.Visible)
                {
                    continue;
                }

                s_MeshShader->SetMat4("u_Model", transform.GetTransform());
                s_MeshShader->SetVec4("u_AlbedoColor", meshRenderer.Material.AlbedoColor);

                switch (meshRenderer.Primitive)
                {
                case MeshPrimitive::Cube:
                default:
                    s_CubeMesh->Draw();
                    break;
                }
            }
        }
    }

    void SceneRenderer::Initialize()
    {
        if (s_Initialized)
        {
            return;
        }

        const std::string meshVertexSource = R"(
            #version 410 core
            layout (location = 0) in vec3 a_Position;
            layout (location = 1) in vec3 a_Normal;
            layout (location = 2) in vec2 a_TexCoord;

            uniform mat4 u_Projection;
            uniform mat4 u_View;
            uniform mat4 u_Model;

            out vec3 v_Normal;
            out vec3 v_WorldPosition;

            void main()
            {
                vec4 worldPosition = u_Model * vec4(a_Position, 1.0);
                v_WorldPosition = worldPosition.xyz;
                v_Normal = mat3(transpose(inverse(u_Model))) * a_Normal;
                gl_Position = u_Projection * u_View * worldPosition;
            }
        )";

        const std::string meshFragmentSource = R"(
            #version 410 core
            struct DirectionalLight
            {
                vec3 Direction;
                vec3 Color;
                float Intensity;
            };

            in vec3 v_Normal;
            in vec3 v_WorldPosition;

            uniform DirectionalLight u_Light;
            uniform vec3 u_CameraPosition;
            uniform vec4 u_AlbedoColor;

            layout (location = 0) out vec4 o_Color;

            void main()
            {
                vec3 normal = normalize(v_Normal);
                vec3 lightDir = normalize(-u_Light.Direction);
                vec3 viewDir = normalize(u_CameraPosition - v_WorldPosition);
                vec3 halfDir = normalize(lightDir + viewDir);

                float diffuse = max(dot(normal, lightDir), 0.0);
                float specular = pow(max(dot(normal, halfDir), 0.0), 32.0);
                vec3 ambient = vec3(0.18);
                vec3 lighting = ambient + (diffuse + specular * 0.15) * u_Light.Color * u_Light.Intensity;
                o_Color = vec4(u_AlbedoColor.rgb * lighting, u_AlbedoColor.a);
            }
        )";

        const std::string gridVertexSource = R"(
            #version 410 core
            layout (location = 0) in vec3 a_Position;

            uniform mat4 u_ViewProjection;

            void main()
            {
                gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
            }
        )";

        const std::string gridFragmentSource = R"(
            #version 410 core
            layout (location = 0) out vec4 o_Color;

            void main()
            {
                o_Color = vec4(0.24, 0.25, 0.30, 1.0);
            }
        )";

        s_MeshShader = CreateRef<Shader>("MeshShader", meshVertexSource, meshFragmentSource);
        s_GridShader = CreateRef<Shader>("GridShader", gridVertexSource, gridFragmentSource);
        s_CubeMesh = Mesh::CreateCube();
        CreateGrid();

        s_Initialized = true;
    }

    void SceneRenderer::Shutdown()
    {
        if (!s_Initialized)
        {
            return;
        }

        glDeleteVertexArrays(1, &s_GridVertexArray);
        glDeleteBuffers(1, &s_GridVertexBuffer);
        s_GridVertexArray = 0;
        s_GridVertexBuffer = 0;
        s_GridVertexCount = 0;
        s_CubeMesh.reset();
        s_MeshShader.reset();
        s_GridShader.reset();
        s_Initialized = false;
    }

    void SceneRenderer::RenderEditorScene(Scene& scene, const EditorCamera& camera)
    {
        Initialize();

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.05f, 0.06f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        s_GridShader->Bind();
        s_GridShader->SetMat4("u_ViewProjection", camera.GetViewProjection());
        glBindVertexArray(s_GridVertexArray);
        glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(s_GridVertexCount));

        DrawScene(scene, camera.GetProjection(), camera.GetViewMatrix(), camera.GetPosition());
    }

    void SceneRenderer::RenderRuntimeScene(Scene& scene, const glm::mat4& projection, const glm::mat4& view, const glm::vec3& cameraPosition)
    {
        Initialize();

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.07f, 0.08f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        DrawScene(scene, projection, view, cameraPosition);
    }
}
