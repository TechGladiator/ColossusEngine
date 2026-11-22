#include "Sandbox/Scripts/SandboxScripts.h"

#include <algorithm>
#include <memory>
#include <string>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "Engine/Platform/Input.h"
#include "Engine/Scripting/ScriptingSystem.h"

namespace Colossus
{
    namespace
    {
        class SoulsPlayerControllerScript final : public NativeScriptInstance
        {
        public:
            void OnUpdate(Timestep timestep) override
            {
                auto& transform = GetEntity().Transform();
                auto& rigidbody = GetEntity().Rigidbody();
                const float moveSpeed = GetFloatParameter("MoveSpeed", 4.5f);
                const float dodgeSpeed = GetFloatParameter("DodgeSpeed", 11.0f);
                const float dodgeDuration = GetFloatParameter("DodgeDuration", 0.2f);
                const float attackDuration = GetFloatParameter("AttackDuration", 0.35f);

                glm::vec3 inputDirection { 0.0f, 0.0f, 0.0f };
                if (Input::IsKeyPressed(GLFW_KEY_W))
                {
                    inputDirection.z -= 1.0f;
                }
                if (Input::IsKeyPressed(GLFW_KEY_S))
                {
                    inputDirection.z += 1.0f;
                }
                if (Input::IsKeyPressed(GLFW_KEY_A))
                {
                    inputDirection.x -= 1.0f;
                }
                if (Input::IsKeyPressed(GLFW_KEY_D))
                {
                    inputDirection.x += 1.0f;
                }

                if (glm::dot(inputDirection, inputDirection) > 0.0f)
                {
                    inputDirection = glm::normalize(inputDirection);
                }

                const bool dodgePressed = Input::IsKeyPressed(GLFW_KEY_SPACE);
                if (dodgePressed && !m_WasDodgePressed)
                {
                    m_DodgeTimer = dodgeDuration;
                }
                m_WasDodgePressed = dodgePressed;

                const bool attackPressed = Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
                if (attackPressed && !m_WasAttackPressed)
                {
                    m_AttackTimer = attackDuration;
                }
                m_WasAttackPressed = attackPressed;

                m_DodgeTimer = std::max(0.0f, m_DodgeTimer - timestep.GetSeconds());
                m_AttackTimer = std::max(0.0f, m_AttackTimer - timestep.GetSeconds());

                const float currentMoveSpeed = m_DodgeTimer > 0.0f ? dodgeSpeed : moveSpeed;
                if (rigidbody.has_value())
                {
                    rigidbody->Velocity.x = inputDirection.x * currentMoveSpeed;
                    rigidbody->Velocity.z = inputDirection.z * currentMoveSpeed;
                }
                else
                {
                    transform.Translation += inputDirection * currentMoveSpeed * timestep.GetSeconds();
                }

                if (GetEntity().MeshRenderer().has_value())
                {
                    auto& albedo = GetEntity().MeshRenderer()->AlbedoColor;
                    if (m_AttackTimer > 0.0f)
                    {
                        albedo = { 0.95f, 0.9f, 0.45f, 1.0f };
                    }
                    else if (m_DodgeTimer > 0.0f)
                    {
                        albedo = { 0.55f, 0.85f, 1.0f, 1.0f };
                    }
                    else
                    {
                        albedo = { 0.65f, 0.65f, 0.72f, 1.0f };
                    }
                }
            }

        private:
            float m_DodgeTimer = 0.0f;
            float m_AttackTimer = 0.0f;
            bool m_WasDodgePressed = false;
            bool m_WasAttackPressed = false;
        };

        class SoulsEnemyKnightScript final : public NativeScriptInstance
        {
        public:
            void OnCreate() override
            {
                m_AnchorPoint = GetEntity().Transform().Translation;
            }

            void OnUpdate(Timestep timestep) override
            {
                auto& transform = GetEntity().Transform();
                auto& rigidbody = GetEntity().Rigidbody();
                const float chaseSpeed = GetFloatParameter("ChaseSpeed", 2.2f);
                const float lungeStrength = GetFloatParameter("LungeStrength", 4.0f);

                const glm::vec3 toAnchor = m_AnchorPoint - transform.Translation;
                glm::vec3 velocity { 0.0f, 0.0f, 0.0f };

                const glm::vec3 toAnchorXZ { toAnchor.x, 0.0f, toAnchor.z };
                if (glm::dot(toAnchorXZ, toAnchorXZ) > 0.15f)
                {
                    const glm::vec3 direction = glm::normalize(toAnchorXZ);
                    velocity = direction * chaseSpeed;
                }

                if (m_LungeCooldown > 0.0f)
                {
                    m_LungeCooldown = std::max(0.0f, m_LungeCooldown - timestep.GetSeconds());
                }

                if (m_LastHitTimer > 0.0f)
                {
                    m_LastHitTimer = std::max(0.0f, m_LastHitTimer - timestep.GetSeconds());
                }

                if (rigidbody.has_value())
                {
                    rigidbody->Velocity.x = velocity.x;
                    rigidbody->Velocity.z = velocity.z;
                }
                else
                {
                    transform.Translation += velocity * timestep.GetSeconds();
                }

                if (GetEntity().MeshRenderer().has_value())
                {
                    GetEntity().MeshRenderer()->AlbedoColor = m_LastHitTimer > 0.0f
                        ? glm::vec4 { 1.0f, 0.3f, 0.3f, 1.0f }
                        : glm::vec4 { 0.45f, 0.2f, 0.2f, 1.0f };
                }

                if (m_ShouldLunge && m_LungeCooldown <= 0.0f)
                {
                    m_ShouldLunge = false;
                    m_LungeCooldown = 1.25f;
                    const glm::vec3 forward = glm::dot(velocity, velocity) > 0.0f ? glm::normalize(velocity) : glm::vec3(0.0f, 0.0f, 1.0f);
                    if (rigidbody.has_value())
                    {
                        rigidbody->Velocity.x += forward.x * lungeStrength;
                        rigidbody->Velocity.z += forward.z * lungeStrength;
                    }
                    else
                    {
                        transform.Translation += forward * lungeStrength * timestep.GetSeconds();
                    }
                }
            }

            void OnCollisionEnter(Entity other) override
            {
                if (other && other.Tag().Tag.find("Player") != std::string::npos)
                {
                    m_LastHitTimer = 0.2f;
                    m_ShouldLunge = true;
                }
            }

        private:
            glm::vec3 m_AnchorPoint { 0.0f, 0.0f, 0.0f };
            float m_LungeCooldown = 0.0f;
            float m_LastHitTimer = 0.0f;
            bool m_ShouldLunge = false;
        };
    }

    void RegisterSandboxScripts(ScriptingSystem& scripting)
    {
        scripting.RegisterScript("SoulsPlayerController", []() { return std::make_unique<SoulsPlayerControllerScript>(); });
        scripting.RegisterScript("SoulsEnemyKnight", []() { return std::make_unique<SoulsEnemyKnightScript>(); });
    }
}
