#include "Editor/Panels/SceneHierarchyPanel.h"

#include <algorithm>
#include <cctype>
#include <string>

#include <imgui.h>

namespace Colossus::Editor
{
    namespace
    {
        std::string ToLower(std::string value)
        {
            std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            });
            return value;
        }
    }

    void SceneHierarchyPanel::SetContext(const Ref<Scene>& scene)
    {
        m_Context = scene;
    }

    SceneHierarchyResult SceneHierarchyPanel::OnImGuiRender(Entity& selectionContext, bool allowEditing)
    {
        SceneHierarchyResult result;
        ImGui::Begin("Scene Hierarchy");

        if (m_Context)
        {
            ImGui::InputTextWithHint("##HierarchyFilter", "Filter entities", m_FilterBuffer, sizeof(m_FilterBuffer));
            ImGui::Separator();

            Entity entityToDuplicate;
            Entity entityToDelete;
            const std::string filter = ToLower(m_FilterBuffer);

            for (const UUID id : m_Context->GetEntityOrder())
            {
                Entity entity = m_Context->GetEntity(id);
                if (!entity)
                {
                    continue;
                }

                if (!filter.empty() && ToLower(entity.Tag().Tag).find(filter) == std::string::npos)
                {
                    continue;
                }

                const ImGuiTreeNodeFlags flags =
                    (selectionContext == entity ? ImGuiTreeNodeFlags_Selected : 0) |
                    ImGuiTreeNodeFlags_OpenOnArrow |
                    ImGuiTreeNodeFlags_SpanAvailWidth |
                    ImGuiTreeNodeFlags_Leaf;

                const bool opened = ImGui::TreeNodeEx(reinterpret_cast<void*>(static_cast<uint64_t>(id.Value())), flags, "%s", entity.Tag().Tag.c_str());
                if (ImGui::IsItemClicked())
                {
                    selectionContext = entity;
                }

                bool deleteEntity = false;
                if (allowEditing && ImGui::BeginPopupContextItem())
                {
                    if (ImGui::MenuItem("Duplicate"))
                    {
                        entityToDuplicate = entity;
                    }
                    if (ImGui::MenuItem("Delete"))
                    {
                        deleteEntity = true;
                    }
                    ImGui::EndPopup();
                }

                if (opened)
                {
                    ImGui::TreePop();
                }

                if (deleteEntity)
                {
                    entityToDelete = entity;
                    break;
                }
            }

            if (entityToDuplicate)
            {
                selectionContext = m_Context->DuplicateEntity(entityToDuplicate);
                result.SceneModified = true;
            }

            if (entityToDelete)
            {
                m_Context->DestroyEntity(entityToDelete);
                if (selectionContext == entityToDelete)
                {
                    selectionContext = {};
                }
                result.SceneModified = true;
            }

            if (ImGui::IsMouseDown(ImGuiMouseButton_Left) && ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered())
            {
                selectionContext = {};
            }

            if (allowEditing && ImGui::BeginPopupContextWindow("SceneHierarchyCreate", ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems))
            {
                if (ImGui::MenuItem("Create Empty Entity"))
                {
                    selectionContext = m_Context->CreateEntity("Empty Entity");
                    result.SceneModified = true;
                }
                if (ImGui::MenuItem("Create Cube"))
                {
                    selectionContext = m_Context->CreateEntity("Cube");
                    selectionContext.MeshRenderer() = MeshRendererComponent {};
                    selectionContext.MeshRenderer()->Primitive = PrimitiveMesh::Cube;
                    result.SceneModified = true;
                }
                if (ImGui::MenuItem("Create Plane"))
                {
                    selectionContext = m_Context->CreateEntity("Plane");
                    selectionContext.MeshRenderer() = MeshRendererComponent {};
                    selectionContext.MeshRenderer()->Primitive = PrimitiveMesh::Plane;
                    result.SceneModified = true;
                }
                if (ImGui::MenuItem("Create Sphere"))
                {
                    selectionContext = m_Context->CreateEntity("Sphere");
                    selectionContext.MeshRenderer() = MeshRendererComponent {};
                    selectionContext.MeshRenderer()->Primitive = PrimitiveMesh::Sphere;
                    result.SceneModified = true;
                }
                if (ImGui::MenuItem("Create Camera"))
                {
                    selectionContext = m_Context->CreateEntity("Camera");
                    selectionContext.Camera() = CameraComponent {};
                    result.SceneModified = true;
                }
                if (ImGui::MenuItem("Create Directional Light"))
                {
                    selectionContext = m_Context->CreateEntity("Directional Light");
                    selectionContext.Light() = LightComponent {};
                    result.SceneModified = true;
                }
                if (ImGui::MenuItem("Create Point Light"))
                {
                    selectionContext = m_Context->CreateEntity("Point Light");
                    selectionContext.Light() = LightComponent {};
                    selectionContext.Light()->Type = LightType::Point;
                    selectionContext.Light()->Intensity = 3.0f;
                    selectionContext.Light()->Range = 8.0f;
                    selectionContext.Transform().Translation = { 0.0f, 2.0f, 0.0f };
                    result.SceneModified = true;
                }
                ImGui::EndPopup();
            }
        }

        ImGui::End();
        return result;
    }
}
