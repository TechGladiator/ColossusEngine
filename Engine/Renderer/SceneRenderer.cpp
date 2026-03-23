#include "Engine/Renderer/SceneRenderer.h"

#include <filesystem>
#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "Engine/Renderer/Material.h"
#include "Engine/Renderer/Mesh.h"
#include "Engine/Renderer/Shader.h"
#include "Engine/Renderer/Texture2D.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    SceneRenderer::SceneRenderer()
    {
        m_LitShader = CreateRef<Shader>(std::filesystem::path(COLOSSUS_PROJECT_ROOT) / "Editor/Resources/Shaders/BasicLit.glsl");
        m_GridShader = CreateRef<Shader>(std::filesystem::path(COLOSSUS_PROJECT_ROOT) / "Editor/Resources/Shaders/Grid.glsl");
        m_CubeMesh = CreateRef<Mesh>(Mesh::CreateCube());
        m_PlaneMesh = CreateRef<Mesh>(Mesh::CreatePlane());
        m_SphereMesh = CreateRef<Mesh>(Mesh::CreateSphere());
        m_FallbackTexture = Texture2D::CreateCheckerboard();
    }

    void SceneRenderer::RenderScene(const Scene& scene, AssetManager& assetManager, const glm::mat4& viewProjection, const glm::vec3& cameraPosition)
    {
        glm::vec3 lightDirection(-0.5f, -1.0f, -0.3f);
        glm::vec3 lightColor(1.0f);
        float lightIntensity = 1.25f;
        bool hasPointLight = false;
        glm::vec3 pointLightPosition(0.0f, 2.0f, 0.0f);
        glm::vec3 pointLightColor(1.0f);
        float pointLightIntensity = 0.0f;
        float pointLightRange = 1.0f;

        for (const auto id : scene.GetEntityOrder())
        {
            const auto* data = scene.TryGetEntityData(id);
            if (data == nullptr || !data->Light.has_value())
            {
                continue;
            }

            if (data->Light->Type == LightType::Directional)
            {
                lightDirection = glm::normalize(data->Light->Direction);
                lightColor = data->Light->Color;
                lightIntensity = data->Light->Intensity;
                continue;
            }

            if (!hasPointLight && data->Light->Type == LightType::Point)
            {
                hasPointLight = true;
                pointLightPosition = data->Transform.Translation;
                pointLightColor = data->Light->Color;
                pointLightIntensity = data->Light->Intensity;
                pointLightRange = data->Light->Range;
            }
        }

        m_LitShader->Bind();
        m_LitShader->SetMat4("u_ViewProjection", viewProjection);
        m_LitShader->SetFloat3("u_CameraPosition", cameraPosition);
        m_LitShader->SetFloat3("u_DirectionalLight.Direction", lightDirection);
        m_LitShader->SetFloat3("u_DirectionalLight.Color", lightColor);
        m_LitShader->SetFloat("u_DirectionalLight.Intensity", lightIntensity);
        m_LitShader->SetInt("u_HasPointLight", hasPointLight ? 1 : 0);
        m_LitShader->SetFloat3("u_PointLight.Position", pointLightPosition);
        m_LitShader->SetFloat3("u_PointLight.Color", pointLightColor);
        m_LitShader->SetFloat("u_PointLight.Intensity", pointLightIntensity);
        m_LitShader->SetFloat("u_PointLight.Range", pointLightRange);

        for (const auto id : scene.GetEntityOrder())
        {
            const auto* data = scene.TryGetEntityData(id);
            if (data == nullptr || !data->MeshRenderer.has_value())
            {
                continue;
            }

            m_LitShader->SetMat4("u_Model", data->Transform.GetTransform());

            Material material;
            material.SetAlbedoColor(data->MeshRenderer->AlbedoColor);
            if (Ref<Texture2D> texture = assetManager.GetTexture(data->MeshRenderer->AlbedoTextureAsset))
            {
                material.SetAlbedoTexture(texture);
            }
            else
            {
                material.SetAlbedoTexture(m_FallbackTexture);
            }
            material.Bind(*m_LitShader);

            if (Ref<Mesh> importedMesh = assetManager.GetMesh(data->MeshRenderer->MeshAsset))
            {
                importedMesh->Draw();
            }
            else
            {
                switch (data->MeshRenderer->Primitive)
                {
                case PrimitiveMesh::Plane:
                    m_PlaneMesh->Draw();
                    break;
                case PrimitiveMesh::Sphere:
                    m_SphereMesh->Draw();
                    break;
                case PrimitiveMesh::Cube:
                default:
                    m_CubeMesh->Draw();
                    break;
                }
            }
        }
    }

    void SceneRenderer::RenderGrid(const glm::mat4& viewProjection)
    {
        static unsigned int vao = 0;
        static unsigned int vbo = 0;
        static unsigned int vertexCount = 0;

        if (vao == 0)
        {
            std::vector<glm::vec3> vertices;
            constexpr int halfGridSize = 20;
            constexpr float spacing = 1.0f;

            for (int i = -halfGridSize; i <= halfGridSize; ++i)
            {
                vertices.emplace_back(i * spacing, 0.0f, -halfGridSize * spacing);
                vertices.emplace_back(i * spacing, 0.0f, halfGridSize * spacing);
                vertices.emplace_back(-halfGridSize * spacing, 0.0f, i * spacing);
                vertices.emplace_back(halfGridSize * spacing, 0.0f, i * spacing);
            }

            vertexCount = static_cast<unsigned int>(vertices.size());

            glCreateVertexArrays(1, &vao);
            glCreateBuffers(1, &vbo);
            glNamedBufferData(vbo, static_cast<GLsizeiptr>(vertices.size() * sizeof(glm::vec3)), vertices.data(), GL_STATIC_DRAW);
            glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(glm::vec3));
            glEnableVertexArrayAttrib(vao, 0);
            glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, 0);
            glVertexArrayAttribBinding(vao, 0, 0);
        }

        m_GridShader->Bind();
        m_GridShader->SetMat4("u_ViewProjection", viewProjection);

        glBindVertexArray(vao);
        glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(vertexCount));
    }
}
