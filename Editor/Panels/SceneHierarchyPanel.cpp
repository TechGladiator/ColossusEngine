#include "Editor/Panels/SceneHierarchyPanel.h"

#include <imgui.h>

namespace Colossus::Editor
{
    void SceneHierarchyPanel::SetContext(const Ref<Scene>& scene)
    {
        m_Context = scene;
    }

    void SceneHierarchyPanel::OnImGuiRender(Entity& selectionContext)
    {
        ImGui::Begin("Scene Hierarchy");

        if (m_Context)
        {
            Entity entityToDuplicate;
            Entity entityToDelete;

            for (const UUID id : m_Context->GetEntityOrder())
            {
                Entity entity = m_Context->GetEntity(id);
                if (!entity)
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
                if (ImGui::BeginPopupContextItem())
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
            }

            if (entityToDelete)
            {
                m_Context->DestroyEntity(entityToDelete);
                if (selectionContext == entityToDelete)
                {
                    selectionContext = {};
                }
            }

            if (ImGui::IsMouseDown(ImGuiMouseButton_Left) && ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered())
            {
                selectionContext = {};
            }

            if (ImGui::BeginPopupContextWindow("SceneHierarchyCreate", ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems))
            {
                if (ImGui::MenuItem("Create Empty Entity"))
                {
                    selectionContext = m_Context->CreateEntity("Empty Entity");
                }
                if (ImGui::MenuItem("Create Cube"))
                {
                    selectionContext = m_Context->CreateEntity("Cube");
                    selectionContext.MeshRenderer() = MeshRendererComponent {};
                }
                if (ImGui::MenuItem("Create Camera"))
                {
                    selectionContext = m_Context->CreateEntity("Camera");
                    selectionContext.Camera() = CameraComponent {};
                }
                if (ImGui::MenuItem("Create Directional Light"))
                {
                    selectionContext = m_Context->CreateEntity("Directional Light");
                    selectionContext.Light() = LightComponent {};
                }
                ImGui::EndPopup();
            }
        }

        ImGui::End();
    }
}
