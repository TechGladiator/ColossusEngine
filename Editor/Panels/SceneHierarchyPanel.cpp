#include "Editor/Panels/SceneHierarchyPanel.h"

#include "Scene/Components.h"
#include "Scene/Scene.h"

#include <imgui.h>

#include <array>
#include <cstring>
#include <string>

namespace Colossus
{
    namespace
    {
        static void DrawVec3Control(const char* label, glm::vec3& values, float resetValue = 0.0f, float columnWidth = 100.0f)
        {
            ImGui::PushID(label);
            ImGui::Columns(2);
            ImGui::SetColumnWidth(0, columnWidth);
            ImGui::TextUnformatted(label);
            ImGui::NextColumn();

            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2 {0.0f, 0.0f});

            const float lineHeight = ImGui::GetFontSize() + ImGui::GetStyle().FramePadding.y * 2.0f;
            const ImVec2 buttonSize = {lineHeight + 3.0f, lineHeight};

            auto axisButton = [&](const char* axisLabel, float& value, const ImVec4& color)
            {
                ImGui::PushStyleColor(ImGuiCol_Button, color);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, color);
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, color);
                if (ImGui::Button(axisLabel, buttonSize))
                {
                    value = resetValue;
                }
                ImGui::PopStyleColor(3);
                ImGui::SameLine();
                ImGui::SetNextItemWidth(ImGui::CalcItemWidth() / 3.0f - 2.0f);
                ImGui::DragFloat(("##" + std::string(axisLabel)).c_str(), &value, 0.1f);
            };

            axisButton("X", values.x, ImVec4 {0.70f, 0.18f, 0.18f, 1.0f});
            ImGui::SameLine();
            axisButton("Y", values.y, ImVec4 {0.20f, 0.55f, 0.20f, 1.0f});
            ImGui::SameLine();
            axisButton("Z", values.z, ImVec4 {0.18f, 0.32f, 0.72f, 1.0f});

            ImGui::PopStyleVar();
            ImGui::Columns(1);
            ImGui::PopID();
        }

        template<typename TComponent, typename TFunction>
        static void DrawComponent(const char* name, Entity entity, TFunction&& function, bool removable = true)
        {
            if (!entity.HasComponent<TComponent>())
            {
                return;
            }

            auto& component = entity.GetComponent<TComponent>();
            const ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed |
                ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_FramePadding;

            bool removeComponent = false;
            ImVec2 contentRegion = ImGui::GetContentRegionAvail();

            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2 {4.0f, 4.0f});
            const bool open = ImGui::TreeNodeEx(reinterpret_cast<void*>(typeid(TComponent).hash_code()), flags, "%s", name);
            ImGui::PopStyleVar();

            if (removable)
            {
                ImGui::SameLine(contentRegion.x - 25.0f);
                if (ImGui::Button("+"))
                {
                    ImGui::OpenPopup("ComponentSettings");
                }

                if (ImGui::BeginPopup("ComponentSettings"))
                {
                    if (ImGui::MenuItem("Remove component"))
                    {
                        removeComponent = true;
                    }
                    ImGui::EndPopup();
                }
            }

            if (open)
            {
                function(component);
                ImGui::TreePop();
            }

            if (removeComponent)
            {
                entity.RemoveComponent<TComponent>();
            }
        }
    }

    SceneHierarchyPanel::SceneHierarchyPanel(const Ref<Scene>& context)
    {
        SetContext(context);
    }

    void SceneHierarchyPanel::SetContext(const Ref<Scene>& context)
    {
        m_Context = context;
        m_SelectionContext = {};
    }

    void SceneHierarchyPanel::OnImGuiRender()
    {
        ImGui::Begin("Scene Hierarchy");

        if (m_Context)
        {
            auto view = m_Context->Registry().view<IDComponent, TagComponent>();
            for (auto entityHandle : view)
            {
                DrawEntityNode({entityHandle, m_Context.get()});
            }

            if (ImGui::IsMouseDown(0) && ImGui::IsWindowHovered())
            {
                m_SelectionContext = {};
            }

            if (ImGui::BeginPopupContextWindow(nullptr, ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems))
            {
                if (ImGui::MenuItem("Create Empty Entity"))
                {
                    m_Context->CreateEntity("Empty Entity");
                }

                if (ImGui::MenuItem("Create Camera"))
                {
                    Entity entity = m_Context->CreateEntity("Camera");
                    entity.AddComponent<CameraComponent>();
                }

                if (ImGui::MenuItem("Create Light"))
                {
                    Entity entity = m_Context->CreateEntity("Directional Light");
                    entity.AddComponent<LightComponent>();
                }

                if (ImGui::MenuItem("Create Cube"))
                {
                    Entity entity = m_Context->CreateEntity("Cube");
                    entity.AddComponent<MeshRendererComponent>();
                }

                ImGui::EndPopup();
            }
        }

        ImGui::End();

        ImGui::Begin("Inspector");
        if (m_SelectionContext)
        {
            DrawComponents(m_SelectionContext);
        }
        ImGui::End();
    }

    void SceneHierarchyPanel::DrawEntityNode(Entity entity)
    {
        auto& tag = entity.GetComponent<TagComponent>().Tag;
        const ImGuiTreeNodeFlags flags = ((m_SelectionContext == entity) ? ImGuiTreeNodeFlags_Selected : 0) |
            ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
        const bool opened = ImGui::TreeNodeEx(reinterpret_cast<void*>(static_cast<uint64_t>(entity.GetUUID())), flags, "%s", tag.c_str());

        if (ImGui::IsItemClicked())
        {
            m_SelectionContext = entity;
        }

        bool entityDeleted = false;
        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::MenuItem("Delete Entity"))
            {
                entityDeleted = true;
            }
            ImGui::EndPopup();
        }

        if (opened)
        {
            ImGui::TreePop();
        }

        if (entityDeleted)
        {
            if (m_SelectionContext == entity)
            {
                m_SelectionContext = {};
            }

            m_Context->DestroyEntity(entity);
        }
    }

    void SceneHierarchyPanel::DrawComponents(Entity entity)
    {
        if (entity.HasComponent<TagComponent>())
        {
            auto& tag = entity.GetComponent<TagComponent>().Tag;
            std::array<char, 256> buffer {};
            std::strncpy(buffer.data(), tag.c_str(), buffer.size() - 1);
            if (ImGui::InputText("Tag", buffer.data(), buffer.size()))
            {
                tag = buffer.data();
            }
        }

        ImGui::SameLine();
        if (ImGui::Button("Add Component"))
        {
            ImGui::OpenPopup("AddComponent");
        }

        if (ImGui::BeginPopup("AddComponent"))
        {
            if (!entity.HasComponent<CameraComponent>() && ImGui::MenuItem("Camera"))
            {
                entity.AddComponent<CameraComponent>();
                ImGui::CloseCurrentPopup();
            }

            if (!entity.HasComponent<LightComponent>() && ImGui::MenuItem("Light"))
            {
                entity.AddComponent<LightComponent>();
                ImGui::CloseCurrentPopup();
            }

            if (!entity.HasComponent<MeshRendererComponent>() && ImGui::MenuItem("Mesh Renderer"))
            {
                entity.AddComponent<MeshRendererComponent>();
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }

        DrawComponent<TransformComponent>("Transform", entity, [](auto& component)
        {
            DrawVec3Control("Translation", component.Translation);
            DrawVec3Control("Rotation", component.Rotation);
            DrawVec3Control("Scale", component.Scale, 1.0f);
        }, false);

        DrawComponent<CameraComponent>("Camera", entity, [](auto& component)
        {
            ImGui::Checkbox("Primary", &component.Primary);
            ImGui::Checkbox("Fixed Aspect Ratio", &component.FixedAspectRatio);

            float verticalFov = component.Camera.GetVerticalFOV();
            float nearClip = component.Camera.GetNearClip();
            float farClip = component.Camera.GetFarClip();

            if (ImGui::DragFloat("Vertical FOV", &verticalFov, 0.1f, 1.0f, 120.0f) |
                ImGui::DragFloat("Near Clip", &nearClip, 0.01f, 0.01f, 100.0f) |
                ImGui::DragFloat("Far Clip", &farClip, 1.0f, 1.0f, 5000.0f))
            {
                component.Camera.SetPerspective(verticalFov, nearClip, farClip);
            }
        });

        DrawComponent<LightComponent>("Light", entity, [](auto& component)
        {
            static const char* lightTypes[] = {"Directional", "Point"};
            int lightType = static_cast<int>(component.Type);
            if (ImGui::Combo("Type", &lightType, lightTypes, IM_ARRAYSIZE(lightTypes)))
            {
                component.Type = static_cast<LightType>(lightType);
            }

            ImGui::DragFloat3("Direction", &component.Direction.x, 0.05f, -1.0f, 1.0f);
            ImGui::ColorEdit3("Color", &component.Color.x);
            ImGui::DragFloat("Intensity", &component.Intensity, 0.05f, 0.0f, 25.0f);
            ImGui::DragFloat("Range", &component.Range, 0.1f, 0.1f, 1000.0f);
        });

        DrawComponent<MeshRendererComponent>("Mesh Renderer", entity, [](auto& component)
        {
            static const char* primitives[] = {"Cube"};
            int primitive = static_cast<int>(component.Primitive);
            if (ImGui::Combo("Primitive", &primitive, primitives, IM_ARRAYSIZE(primitives)))
            {
                component.Primitive = static_cast<MeshPrimitive>(primitive);
            }

            ImGui::Checkbox("Visible", &component.Visible);
            ImGui::ColorEdit4("Albedo", &component.Material.AlbedoColor.x);
        });
    }
}
