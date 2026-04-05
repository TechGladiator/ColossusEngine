#include "Editor/Panels/InspectorPanel.h"

#include <cstdio>
#include <optional>
#include <string>

#include <imgui.h>
#include <glm/gtc/type_ptr.hpp>

#include "Engine/Core/Application.h"
#include "Engine/Scripting/ScriptingSystem.h"

namespace Colossus::Editor
{
    namespace
    {
        constexpr const char* AssetPayloadType = "COLOSSUS_ASSET_HANDLE";

        struct AxisPalette
        {
            ImVec4 Button;
            ImVec4 ButtonHovered;
            ImVec4 ButtonActive;
        };

        constexpr AxisPalette GetAxisPalette(const char* axisLabel)
        {
            switch (axisLabel[0])
            {
            case 'X':
                return AxisPalette {
                    ImVec4 { 0.82f, 0.24f, 0.24f, 1.0f },
                    ImVec4 { 0.92f, 0.34f, 0.34f, 1.0f },
                    ImVec4 { 0.68f, 0.18f, 0.18f, 1.0f }
                };
            case 'Y':
                return AxisPalette {
                    ImVec4 { 0.25f, 0.70f, 0.30f, 1.0f },
                    ImVec4 { 0.35f, 0.80f, 0.40f, 1.0f },
                    ImVec4 { 0.18f, 0.56f, 0.22f, 1.0f }
                };
            case 'Z':
            default:
                return AxisPalette {
                    ImVec4 { 0.24f, 0.47f, 0.82f, 1.0f },
                    ImVec4 { 0.34f, 0.57f, 0.92f, 1.0f },
                    ImVec4 { 0.18f, 0.36f, 0.68f, 1.0f }
                };
            }
        }

        const char* PrimitiveMeshToString(PrimitiveMesh primitive)
        {
            switch (primitive)
            {
            case PrimitiveMesh::Plane:
                return "Plane";
            case PrimitiveMesh::Sphere:
                return "Sphere";
            case PrimitiveMesh::Cube:
            default:
                return "Cube";
            }
        }

        bool DrawVec3Control(const char* label, glm::vec3& values, float resetValue = 0.0f)
        {
            bool modified = false;

            ImGui::PushID(label);
            ImGui::Columns(2);
            ImGui::SetColumnWidth(0, 100.0f);
            ImGui::TextUnformatted(label);
            ImGui::NextColumn();

            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2 { 4.0f, 4.0f });

            auto drawAxis = [&](const char* axisLabel, float& value, bool placeNextOnSameLine)
            {
                const AxisPalette palette = GetAxisPalette(axisLabel);
                ImGui::PushStyleColor(ImGuiCol_Button, palette.Button);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, palette.ButtonHovered);
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, palette.ButtonActive);
                if (ImGui::Button(axisLabel, ImVec2 { 24.0f, 0.0f }))
                {
                    value = resetValue;
                    modified = true;
                }
                ImGui::PopStyleColor(3);
                ImGui::SameLine();
                ImGui::SetNextItemWidth(70.0f);
                if (ImGui::DragFloat(("##" + std::string(axisLabel)).c_str(), &value, 0.05f))
                {
                    modified = true;
                }
                if (placeNextOnSameLine)
                {
                    ImGui::SameLine();
                }
            };

            drawAxis("X", values.x, true);
            drawAxis("Y", values.y, true);
            drawAxis("Z", values.z, false);

            ImGui::PopStyleVar();
            ImGui::Columns(1);
            ImGui::PopID();

            return modified;
        }

        std::optional<UUID> AcceptAssetDrop()
        {
            if (!ImGui::BeginDragDropTarget())
            {
                return std::nullopt;
            }

            std::optional<UUID> droppedAsset;
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(AssetPayloadType))
            {
                droppedAsset = UUID(*static_cast<const uint64_t*>(payload->Data));
            }

            ImGui::EndDragDropTarget();
            return droppedAsset;
        }

        bool DrawComponentHeader(const char* label, bool allowEditing, bool& removeRequested)
        {
            ImGui::PushID(label);
            const bool open = ImGui::CollapsingHeader(label, ImGuiTreeNodeFlags_DefaultOpen);

            if (allowEditing && ImGui::BeginPopupContextItem("ComponentSettings"))
            {
                if (ImGui::MenuItem("Remove Component"))
                {
                    removeRequested = true;
                }
                ImGui::EndPopup();
            }

            ImGui::PopID();
            return open;
        }

        bool DrawConstraintToggle(const char* label, RigidbodyConstraints& constraints, RigidbodyConstraints flag)
        {
            bool enabled = HasRigidbodyConstraint(constraints, flag);
            if (!ImGui::Checkbox(label, &enabled))
            {
                return false;
            }

            if (enabled)
            {
                constraints |= flag;
            }
            else
            {
                constraints &= ~flag;
            }

            return true;
        }
    }

    bool InspectorPanel::OnImGuiRender(Entity selectionContext, AssetManager& assetManager, UUID selectedAsset, bool allowEditing)
    {
        bool modified = false;
        ImGui::Begin("Inspector");

        if (selectionContext)
        {
            if (!allowEditing)
            {
                ImGui::TextDisabled("Edit mode is required for scene changes.");
            }

            ImGui::BeginDisabled(!allowEditing);

            char buffer[256] {};
            std::snprintf(buffer, sizeof(buffer), "%s", selectionContext.Tag().Tag.c_str());
            if (ImGui::InputText("Tag", buffer, sizeof(buffer)))
            {
                selectionContext.Tag().Tag = buffer;
                modified = true;
            }

            if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
            {
                modified |= DrawVec3Control("Translation", selectionContext.Transform().Translation);

                glm::vec3 rotationDegrees = glm::degrees(selectionContext.Transform().Rotation);
                if (DrawVec3Control("Rotation", rotationDegrees))
                {
                    selectionContext.Transform().Rotation = glm::radians(rotationDegrees);
                    modified = true;
                }

                modified |= DrawVec3Control("Scale", selectionContext.Transform().Scale, 1.0f);
            }

            bool removeComponent = false;
            if (selectionContext.Camera().has_value() && DrawComponentHeader("Camera", allowEditing, removeComponent))
            {
                modified |= ImGui::Checkbox("Primary", &selectionContext.Camera()->Primary);
                modified |= ImGui::DragFloat("Field Of View", &selectionContext.Camera()->FieldOfView, 0.25f, 10.0f, 120.0f);
                modified |= ImGui::DragFloat("Near Clip", &selectionContext.Camera()->NearClip, 0.01f, 0.01f, 10.0f);
                modified |= ImGui::DragFloat("Far Clip", &selectionContext.Camera()->FarClip, 1.0f, 10.0f, 5000.0f);
            }
            if (removeComponent)
            {
                selectionContext.Camera().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.Light().has_value() && DrawComponentHeader("Light", allowEditing, removeComponent))
            {
                int lightType = static_cast<int>(selectionContext.Light()->Type);
                if (ImGui::Combo("Type", &lightType, "Directional\0Point\0"))
                {
                    selectionContext.Light()->Type = static_cast<LightType>(lightType);
                    modified = true;
                }
                modified |= ImGui::ColorEdit3("Color", glm::value_ptr(selectionContext.Light()->Color));
                modified |= ImGui::DragFloat("Intensity", &selectionContext.Light()->Intensity, 0.05f, 0.0f, 10.0f);
                modified |= DrawVec3Control("Direction", selectionContext.Light()->Direction);
                modified |= ImGui::DragFloat("Range", &selectionContext.Light()->Range, 0.1f, 0.1f, 100.0f);
            }
            if (removeComponent)
            {
                selectionContext.Light().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.MeshRenderer().has_value() && DrawComponentHeader("Mesh Renderer", allowEditing, removeComponent))
            {
                const AssetMetadata* meshMetadata = assetManager.GetMetadata(selectionContext.MeshRenderer()->MeshAsset);
                const AssetMetadata* textureMetadata = assetManager.GetMetadata(selectionContext.MeshRenderer()->AlbedoTextureAsset);

                int primitiveIndex = static_cast<int>(selectionContext.MeshRenderer()->Primitive);
                if (ImGui::Combo("Primitive", &primitiveIndex, "Cube\0Plane\0Sphere\0"))
                {
                    selectionContext.MeshRenderer()->Primitive = static_cast<PrimitiveMesh>(primitiveIndex);
                    modified = true;
                }

                ImGui::Button((std::string("Mesh Asset: ") + (meshMetadata != nullptr ? meshMetadata->DisplayName : PrimitiveMeshToString(selectionContext.MeshRenderer()->Primitive))).c_str(), ImVec2(-1.0f, 0.0f));
                if (const auto droppedAsset = AcceptAssetDrop())
                {
                    if (const AssetMetadata* droppedMetadata = assetManager.GetMetadata(*droppedAsset); droppedMetadata != nullptr && droppedMetadata->Type == AssetType::Mesh)
                    {
                        selectionContext.MeshRenderer()->MeshAsset = *droppedAsset;
                        modified = true;
                    }
                }
                if (selectedAsset.Value() != 0)
                {
                    const AssetMetadata* selectedMetadata = assetManager.GetMetadata(selectedAsset);
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Mesh && ImGui::Button("Assign Selected Mesh"))
                    {
                        selectionContext.MeshRenderer()->MeshAsset = selectedAsset;
                        modified = true;
                    }
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Mesh)
                    {
                        ImGui::SameLine();
                    }
                }
                if (ImGui::Button("Clear Mesh Asset"))
                {
                    selectionContext.MeshRenderer()->MeshAsset = {};
                    modified = true;
                }

                ImGui::Button((std::string("Albedo Texture: ") + (textureMetadata != nullptr ? textureMetadata->DisplayName : "Checkerboard")).c_str(), ImVec2(-1.0f, 0.0f));
                if (const auto droppedAsset = AcceptAssetDrop())
                {
                    if (const AssetMetadata* droppedMetadata = assetManager.GetMetadata(*droppedAsset); droppedMetadata != nullptr && droppedMetadata->Type == AssetType::Texture)
                    {
                        selectionContext.MeshRenderer()->AlbedoTextureAsset = *droppedAsset;
                        modified = true;
                    }
                }
                if (selectedAsset.Value() != 0)
                {
                    const AssetMetadata* selectedMetadata = assetManager.GetMetadata(selectedAsset);
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Texture && ImGui::Button("Assign Selected Texture"))
                    {
                        selectionContext.MeshRenderer()->AlbedoTextureAsset = selectedAsset;
                        modified = true;
                    }
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Texture)
                    {
                        ImGui::SameLine();
                    }
                }
                if (ImGui::Button("Clear Texture Asset"))
                {
                    selectionContext.MeshRenderer()->AlbedoTextureAsset = {};
                    modified = true;
                }

                modified |= ImGui::ColorEdit4("Albedo", glm::value_ptr(selectionContext.MeshRenderer()->AlbedoColor));
            }
            if (removeComponent)
            {
                selectionContext.MeshRenderer().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.Spin().has_value() && DrawComponentHeader("Spin", allowEditing, removeComponent))
            {
                modified |= DrawVec3Control("Axis", selectionContext.Spin()->Axis);
                modified |= ImGui::DragFloat("Speed", &selectionContext.Spin()->Speed, 0.05f, -10.0f, 10.0f);
            }
            if (removeComponent)
            {
                selectionContext.Spin().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.Rigidbody().has_value() && DrawComponentHeader("Rigidbody", allowEditing, removeComponent))
            {
                ImGui::TextDisabled("Simulated at a fixed 60 Hz runtime step");
                modified |= ImGui::Checkbox("Enabled", &selectionContext.Rigidbody()->Enabled);
                modified |= ImGui::Checkbox("Dynamic", &selectionContext.Rigidbody()->Dynamic);
                modified |= ImGui::Checkbox("Use Gravity", &selectionContext.Rigidbody()->UseGravity);
                modified |= ImGui::DragFloat("Mass", &selectionContext.Rigidbody()->Mass, 0.05f, 0.01f, 100.0f);
                modified |= DrawVec3Control("Velocity", selectionContext.Rigidbody()->Velocity);
                ImGui::SeparatorText("Constraints");
                modified |= DrawConstraintToggle("Freeze Position X", selectionContext.Rigidbody()->Constraints, RigidbodyConstraints::FreezePositionX);
                modified |= DrawConstraintToggle("Freeze Position Y", selectionContext.Rigidbody()->Constraints, RigidbodyConstraints::FreezePositionY);
                modified |= DrawConstraintToggle("Freeze Position Z", selectionContext.Rigidbody()->Constraints, RigidbodyConstraints::FreezePositionZ);
                modified |= DrawConstraintToggle("Freeze Rotation X", selectionContext.Rigidbody()->Constraints, RigidbodyConstraints::FreezeRotationX);
                modified |= DrawConstraintToggle("Freeze Rotation Y", selectionContext.Rigidbody()->Constraints, RigidbodyConstraints::FreezeRotationY);
                modified |= DrawConstraintToggle("Freeze Rotation Z", selectionContext.Rigidbody()->Constraints, RigidbodyConstraints::FreezeRotationZ);
            }
            if (removeComponent)
            {
                selectionContext.Rigidbody().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.BoxCollider().has_value() && DrawComponentHeader("Box Collider", allowEditing, removeComponent))
            {
                ImGui::TextDisabled("Overlap events only; no collision resolution yet");
                modified |= DrawVec3Control("Half Extents", selectionContext.BoxCollider()->HalfExtents, 0.5f);
                modified |= DrawVec3Control("Offset", selectionContext.BoxCollider()->Offset);
                int colliderMode = selectionContext.BoxCollider()->IsTrigger ? 1 : 0;
                if (ImGui::Combo("Mode", &colliderMode, "Solid\0Trigger\0"))
                {
                    selectionContext.BoxCollider()->IsTrigger = colliderMode == 1;
                    modified = true;
                }
            }
            if (removeComponent)
            {
                selectionContext.BoxCollider().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.AudioSource().has_value() && DrawComponentHeader("Audio Source", allowEditing, removeComponent))
            {
                ImGui::TextDisabled("Playback is simulated only in Phase 3");
                modified |= ImGui::Checkbox("Enabled", &selectionContext.AudioSource()->Enabled);
                modified |= ImGui::Checkbox("Play On Start", &selectionContext.AudioSource()->PlayOnStart);
                modified |= ImGui::Checkbox("Looping", &selectionContext.AudioSource()->Looping);
                modified |= ImGui::Checkbox("Muted", &selectionContext.AudioSource()->Muted);
                modified |= ImGui::DragFloat("Volume", &selectionContext.AudioSource()->Volume, 0.01f, 0.0f, 1.0f);

                char clipPathBuffer[256] {};
                std::snprintf(clipPathBuffer, sizeof(clipPathBuffer), "%s", selectionContext.AudioSource()->ClipPath.c_str());
                if (ImGui::InputText("Clip Path", clipPathBuffer, sizeof(clipPathBuffer)))
                {
                    selectionContext.AudioSource()->ClipPath = clipPathBuffer;
                    modified = true;
                }

                ImGui::Text("Simulated Playing: %s", selectionContext.AudioSource()->SimulatedPlaying ? "Yes" : "No");
            }
            if (removeComponent)
            {
                selectionContext.AudioSource().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.AudioListener().has_value() && DrawComponentHeader("Audio Listener", allowEditing, removeComponent))
            {
                modified |= ImGui::Checkbox("Primary", &selectionContext.AudioListener()->Primary);
                modified |= ImGui::DragFloat("Master Gain", &selectionContext.AudioListener()->MasterGain, 0.01f, 0.0f, 2.0f);
            }
            if (removeComponent)
            {
                selectionContext.AudioListener().reset();
                modified = true;
            }

            removeComponent = false;
            if (selectionContext.NativeScript().has_value() && DrawComponentHeader("Native Script", allowEditing, removeComponent))
            {
                ImGui::TextDisabled("Native C++ script class binding");
                modified |= ImGui::Checkbox("Enabled", &selectionContext.NativeScript()->Enabled);
                
                char classBuffer[128] {};
                std::snprintf(classBuffer, sizeof(classBuffer), "%s", selectionContext.NativeScript()->ClassName.c_str());
                if (ImGui::InputText("Class", classBuffer, sizeof(classBuffer)))
                {
                    selectionContext.NativeScript()->ClassName = classBuffer;
                    modified = true;
                }

                if (const auto* scripting = Application::Get().GetModuleRegistry().Get<ScriptingSystem>())
                {
                    const auto names = scripting->GetScriptNames();
                    if (!names.empty() && ImGui::BeginCombo("Registered Classes", selectionContext.NativeScript()->ClassName.empty() ? "<none>" : selectionContext.NativeScript()->ClassName.c_str()))
                    {
                        for (const auto& name : names)
                        {
                            const bool selected = selectionContext.NativeScript()->ClassName == name;
                            if (ImGui::Selectable(name.c_str(), selected))
                            {
                                selectionContext.NativeScript()->ClassName = name;
                                modified = true;
                            }
                            if (selected)
                            {
                                ImGui::SetItemDefaultFocus();
                            }
                        }
                        ImGui::EndCombo();
                    }
                }

                ImGui::SeparatorText("Parameters");
                for (size_t i = 0; i < selectionContext.NativeScript()->Parameters.size(); ++i)
                {
                    auto& parameter = selectionContext.NativeScript()->Parameters[i];
                    ImGui::PushID(static_cast<int>(i));

                    char parameterName[128] {};
                    std::snprintf(parameterName, sizeof(parameterName), "%s", parameter.Name.c_str());
                    if (ImGui::InputText("Name", parameterName, sizeof(parameterName)))
                    {
                        parameter.Name = parameterName;
                        modified = true;
                    }

                    int parameterType = static_cast<int>(parameter.Type);
                    if (ImGui::Combo("Type", &parameterType, "Float\0Int\0Bool\0String\0"))
                    {
                        parameter.Type = static_cast<NativeScriptFieldType>(parameterType);
                        switch (parameter.Type)
                        {
                        case NativeScriptFieldType::Float:
                            parameter.Value = 0.0f;
                            break;
                        case NativeScriptFieldType::Int:
                            parameter.Value = 0;
                            break;
                        case NativeScriptFieldType::Bool:
                            parameter.Value = false;
                            break;
                        case NativeScriptFieldType::String:
                            parameter.Value = std::string {};
                            break;
                        }
                        modified = true;
                    }

                    switch (parameter.Type)
                    {
                    case NativeScriptFieldType::Float:
                    {
                        float value = std::get<float>(parameter.Value);
                        if (ImGui::DragFloat("Value", &value, 0.05f))
                        {
                            parameter.Value = value;
                            modified = true;
                        }
                        break;
                    }
                    case NativeScriptFieldType::Int:
                    {
                        int value = std::get<int>(parameter.Value);
                        if (ImGui::DragInt("Value", &value))
                        {
                            parameter.Value = value;
                            modified = true;
                        }
                        break;
                    }
                    case NativeScriptFieldType::Bool:
                    {
                        bool value = std::get<bool>(parameter.Value);
                        if (ImGui::Checkbox("Value", &value))
                        {
                            parameter.Value = value;
                            modified = true;
                        }
                        break;
                    }
                    case NativeScriptFieldType::String:
                    {
                        char valueBuffer[256] {};
                        std::snprintf(valueBuffer, sizeof(valueBuffer), "%s", std::get<std::string>(parameter.Value).c_str());
                        if (ImGui::InputText("Value", valueBuffer, sizeof(valueBuffer)))
                        {
                            parameter.Value = std::string(valueBuffer);
                            modified = true;
                        }
                        break;
                    }
                    }

                    if (ImGui::Button("Remove Parameter"))
                    {
                        selectionContext.NativeScript()->Parameters.erase(selectionContext.NativeScript()->Parameters.begin() + static_cast<long>(i));
                        modified = true;
                        ImGui::PopID();
                        break;
                    }

                    ImGui::Separator();
                    ImGui::PopID();
                }

                if (ImGui::Button("Add Parameter"))
                {
                    NativeScriptField field;
                    field.Name = "NewParam";
                    field.Type = NativeScriptFieldType::Float;
                    field.Value = 0.0f;
                    selectionContext.NativeScript()->Parameters.push_back(std::move(field));
                    modified = true;
                }
            }
            if (removeComponent)
            {
                selectionContext.NativeScript().reset();
                modified = true;
            }

            if (ImGui::Button("Add Component"))
            {
                ImGui::OpenPopup("AddComponentPopup");
            }

            if (ImGui::BeginPopup("AddComponentPopup"))
            {
                if (!selectionContext.Camera().has_value() && ImGui::MenuItem("Camera"))
                {
                    selectionContext.Camera() = CameraComponent {};
                    modified = true;
                }
                if (!selectionContext.Light().has_value() && ImGui::MenuItem("Light"))
                {
                    selectionContext.Light() = LightComponent {};
                    modified = true;
                }
                if (!selectionContext.MeshRenderer().has_value() && ImGui::MenuItem("Mesh Renderer"))
                {
                    selectionContext.MeshRenderer() = MeshRendererComponent {};
                    modified = true;
                }
                if (!selectionContext.Spin().has_value() && ImGui::MenuItem("Spin"))
                {
                    selectionContext.Spin() = SpinComponent {};
                    modified = true;
                }
                if (!selectionContext.Rigidbody().has_value() && ImGui::MenuItem("Rigidbody"))
                {
                    selectionContext.Rigidbody() = RigidbodyComponent {};
                    modified = true;
                }
                if (!selectionContext.BoxCollider().has_value() && ImGui::MenuItem("Box Collider"))
                {
                    selectionContext.BoxCollider() = BoxColliderComponent {};
                    modified = true;
                }
                if (!selectionContext.AudioSource().has_value() && ImGui::MenuItem("Audio Source"))
                {
                    selectionContext.AudioSource() = AudioSourceComponent {};
                    modified = true;
                }
                if (!selectionContext.AudioListener().has_value() && ImGui::MenuItem("Audio Listener"))
                {
                    selectionContext.AudioListener() = AudioListenerComponent {};
                    modified = true;
                }
                if (!selectionContext.NativeScript().has_value() && ImGui::MenuItem("Native Script"))
                {
                    selectionContext.NativeScript() = NativeScriptComponent {};
                    modified = true;
                }
                ImGui::EndPopup();
            }

            ImGui::EndDisabled();
        }

        ImGui::End();
        return modified;
    }
}
