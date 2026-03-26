#include "Editor/Panels/InspectorPanel.h"

#include <cstdio>
#include <cstring>

#include <imgui.h>
#include <glm/gtc/type_ptr.hpp>

#include "Engine/Core/Application.h"
#include "Engine/Scripting/ScriptingSystem.h"

namespace Colossus::Editor
{
    namespace
    {
        void DrawVec3Control(const char* label, glm::vec3& values, float resetValue = 0.0f)
        {
            ImGui::PushID(label);
            ImGui::Columns(2);
            ImGui::SetColumnWidth(0, 100.0f);
            ImGui::TextUnformatted(label);
            ImGui::NextColumn();

            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2 { 4.0f, 4.0f });

            auto drawAxis = [&](const char* axisLabel, float& value)
            {
                if (ImGui::Button(axisLabel, ImVec2 { 24.0f, 0.0f }))
                {
                    value = resetValue;
                }
                ImGui::SameLine();
                ImGui::SetNextItemWidth(70.0f);
                ImGui::DragFloat(("##" + std::string(axisLabel)).c_str(), &value, 0.05f);
                ImGui::SameLine();
            };

            drawAxis("X", values.x);
            drawAxis("Y", values.y);
            if (ImGui::Button("Z", ImVec2 { 24.0f, 0.0f }))
            {
                values.z = resetValue;
            }
            ImGui::SameLine();
            ImGui::SetNextItemWidth(70.0f);
            ImGui::DragFloat("##Z", &values.z, 0.05f);

            ImGui::PopStyleVar();
            ImGui::Columns(1);
            ImGui::PopID();
        }
    }

    void InspectorPanel::OnImGuiRender(Entity selectionContext, AssetManager& assetManager, UUID selectedAsset)
    {
        ImGui::Begin("Inspector");

        if (selectionContext)
        {
            char buffer[256] {};
            std::snprintf(buffer, sizeof(buffer), "%s", selectionContext.Tag().Tag.c_str());
            if (ImGui::InputText("Tag", buffer, sizeof(buffer)))
            {
                selectionContext.Tag().Tag = buffer;
            }

            if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
            {
                DrawVec3Control("Translation", selectionContext.Transform().Translation);

                glm::vec3 rotationDegrees = glm::degrees(selectionContext.Transform().Rotation);
                DrawVec3Control("Rotation", rotationDegrees);
                selectionContext.Transform().Rotation = glm::radians(rotationDegrees);

                DrawVec3Control("Scale", selectionContext.Transform().Scale, 1.0f);
            }

            if (selectionContext.Camera().has_value() && ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::Checkbox("Primary", &selectionContext.Camera()->Primary);
                ImGui::DragFloat("Field Of View", &selectionContext.Camera()->FieldOfView, 0.25f, 10.0f, 120.0f);
                ImGui::DragFloat("Near Clip", &selectionContext.Camera()->NearClip, 0.01f, 0.01f, 10.0f);
                ImGui::DragFloat("Far Clip", &selectionContext.Camera()->FarClip, 1.0f, 10.0f, 5000.0f);
            }

            if (selectionContext.Light().has_value() && ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_DefaultOpen))
            {
                int lightType = static_cast<int>(selectionContext.Light()->Type);
                ImGui::Combo("Type", &lightType, "Directional\0Point\0");
                selectionContext.Light()->Type = static_cast<LightType>(lightType);
                ImGui::ColorEdit3("Color", glm::value_ptr(selectionContext.Light()->Color));
                ImGui::DragFloat("Intensity", &selectionContext.Light()->Intensity, 0.05f, 0.0f, 10.0f);
                DrawVec3Control("Direction", selectionContext.Light()->Direction);
                ImGui::DragFloat("Range", &selectionContext.Light()->Range, 0.1f, 0.1f, 100.0f);
            }

            if (selectionContext.MeshRenderer().has_value() && ImGui::CollapsingHeader("Mesh Renderer", ImGuiTreeNodeFlags_DefaultOpen))
            {
                const AssetMetadata* meshMetadata = assetManager.GetMetadata(selectionContext.MeshRenderer()->MeshAsset);
                const AssetMetadata* textureMetadata = assetManager.GetMetadata(selectionContext.MeshRenderer()->AlbedoTextureAsset);

                ImGui::Text("Mesh Asset: %s", meshMetadata != nullptr ? meshMetadata->DisplayName.c_str() : "Primitive Cube");
                if (selectedAsset.Value() != 0)
                {
                    const AssetMetadata* selectedMetadata = assetManager.GetMetadata(selectedAsset);
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Mesh && ImGui::Button("Assign Selected Mesh"))
                    {
                        selectionContext.MeshRenderer()->MeshAsset = selectedAsset;
                    }
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Mesh)
                    {
                        ImGui::SameLine();
                    }
                }
                if (ImGui::Button("Clear Mesh Asset"))
                {
                    selectionContext.MeshRenderer()->MeshAsset = {};
                }

                ImGui::Text("Albedo Texture: %s", textureMetadata != nullptr ? textureMetadata->DisplayName.c_str() : "Checkerboard");
                if (selectedAsset.Value() != 0)
                {
                    const AssetMetadata* selectedMetadata = assetManager.GetMetadata(selectedAsset);
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Texture && ImGui::Button("Assign Selected Texture"))
                    {
                        selectionContext.MeshRenderer()->AlbedoTextureAsset = selectedAsset;
                    }
                    if (selectedMetadata != nullptr && selectedMetadata->Type == AssetType::Texture)
                    {
                        ImGui::SameLine();
                    }
                }
                if (ImGui::Button("Clear Texture Asset"))
                {
                    selectionContext.MeshRenderer()->AlbedoTextureAsset = {};
                }

                ImGui::ColorEdit4("Albedo", glm::value_ptr(selectionContext.MeshRenderer()->AlbedoColor));
            }

            if (selectionContext.Spin().has_value() && ImGui::CollapsingHeader("Spin", ImGuiTreeNodeFlags_DefaultOpen))
            {
                DrawVec3Control("Axis", selectionContext.Spin()->Axis);
                ImGui::DragFloat("Speed", &selectionContext.Spin()->Speed, 0.05f, -10.0f, 10.0f);
            }

            if (selectionContext.Rigidbody().has_value() && ImGui::CollapsingHeader("Rigidbody", ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::TextDisabled("Placeholder physics integration");
                ImGui::Checkbox("Enabled", &selectionContext.Rigidbody()->Enabled);
                ImGui::Checkbox("Dynamic", &selectionContext.Rigidbody()->Dynamic);
                ImGui::Checkbox("Use Gravity", &selectionContext.Rigidbody()->UseGravity);
                ImGui::DragFloat("Mass", &selectionContext.Rigidbody()->Mass, 0.05f, 0.01f, 100.0f);
                DrawVec3Control("Velocity", selectionContext.Rigidbody()->Velocity);
            }

            if (selectionContext.BoxCollider().has_value() && ImGui::CollapsingHeader("Box Collider", ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::TextDisabled("No collision solver yet");
                DrawVec3Control("Half Extents", selectionContext.BoxCollider()->HalfExtents, 0.5f);
                DrawVec3Control("Offset", selectionContext.BoxCollider()->Offset);
                ImGui::Checkbox("Is Trigger", &selectionContext.BoxCollider()->IsTrigger);
            }

            if (selectionContext.AudioSource().has_value() && ImGui::CollapsingHeader("Audio Source", ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::TextDisabled("Playback is simulated only in Phase 3");
                ImGui::Checkbox("Enabled", &selectionContext.AudioSource()->Enabled);
                ImGui::Checkbox("Play On Start", &selectionContext.AudioSource()->PlayOnStart);
                ImGui::Checkbox("Looping", &selectionContext.AudioSource()->Looping);
                ImGui::Checkbox("Muted", &selectionContext.AudioSource()->Muted);
                ImGui::DragFloat("Volume", &selectionContext.AudioSource()->Volume, 0.01f, 0.0f, 1.0f);

                char clipPathBuffer[256] {};
                std::snprintf(clipPathBuffer, sizeof(clipPathBuffer), "%s", selectionContext.AudioSource()->ClipPath.c_str());
                if (ImGui::InputText("Clip Path", clipPathBuffer, sizeof(clipPathBuffer)))
                {
                    selectionContext.AudioSource()->ClipPath = clipPathBuffer;
                }

                ImGui::Text("Simulated Playing: %s", selectionContext.AudioSource()->SimulatedPlaying ? "Yes" : "No");
            }

            if (selectionContext.AudioListener().has_value() && ImGui::CollapsingHeader("Audio Listener", ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::Checkbox("Primary", &selectionContext.AudioListener()->Primary);
                ImGui::DragFloat("Master Gain", &selectionContext.AudioListener()->MasterGain, 0.01f, 0.0f, 2.0f);
            }

            if (selectionContext.NativeScript().has_value() && ImGui::CollapsingHeader("Native Script", ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::TextDisabled("Native C++ script class binding");
                ImGui::Checkbox("Enabled", &selectionContext.NativeScript()->Enabled);

                char classBuffer[128] {};
                std::snprintf(classBuffer, sizeof(classBuffer), "%s", selectionContext.NativeScript()->ClassName.c_str());
                if (ImGui::InputText("Class", classBuffer, sizeof(classBuffer)))
                {
                    selectionContext.NativeScript()->ClassName = classBuffer;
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
                    }

                    switch (parameter.Type)
                    {
                    case NativeScriptFieldType::Float:
                    {
                        float value = std::get<float>(parameter.Value);
                        if (ImGui::DragFloat("Value", &value, 0.05f))
                        {
                            parameter.Value = value;
                        }
                        break;
                    }
                    case NativeScriptFieldType::Int:
                    {
                        int value = std::get<int>(parameter.Value);
                        if (ImGui::DragInt("Value", &value))
                        {
                            parameter.Value = value;
                        }
                        break;
                    }
                    case NativeScriptFieldType::Bool:
                    {
                        bool value = std::get<bool>(parameter.Value);
                        if (ImGui::Checkbox("Value", &value))
                        {
                            parameter.Value = value;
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
                        }
                        break;
                    }
                    }

                    if (ImGui::Button("Remove Parameter"))
                    {
                        selectionContext.NativeScript()->Parameters.erase(selectionContext.NativeScript()->Parameters.begin() + static_cast<long>(i));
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
                }
            }

            if (ImGui::Button("Add Camera"))
            {
                selectionContext.Camera() = CameraComponent {};
            }
            ImGui::SameLine();
            if (ImGui::Button("Add Light"))
            {
                selectionContext.Light() = LightComponent {};
            }
            ImGui::SameLine();
            if (ImGui::Button("Add Mesh"))
            {
                selectionContext.MeshRenderer() = MeshRendererComponent {};
            }
            ImGui::SameLine();
            if (ImGui::Button("Add Spin"))
            {
                selectionContext.Spin() = SpinComponent {};
            }
            ImGui::SameLine();
            if (ImGui::Button("Add Rigidbody"))
            {
                selectionContext.Rigidbody() = RigidbodyComponent {};
            }
            ImGui::SameLine();
            if (ImGui::Button("Add Collider"))
            {
                selectionContext.BoxCollider() = BoxColliderComponent {};
            }
            if (ImGui::Button("Add Audio Source"))
            {
                selectionContext.AudioSource() = AudioSourceComponent {};
            }
            ImGui::SameLine();
            if (ImGui::Button("Add Audio Listener"))
            {
                selectionContext.AudioListener() = AudioListenerComponent {};
            }
            ImGui::SameLine();
            if (ImGui::Button("Add Native Script"))
            {
                selectionContext.NativeScript() = NativeScriptComponent {};
            }
        }

        ImGui::End();
    }
}
