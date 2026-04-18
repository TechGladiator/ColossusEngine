#include "Engine/Physics/PhysicsSystem.h"

#include <algorithm>
#include <vector>

#include <glm/glm.hpp>

#include "Engine/Core/Application.h"
#include "Engine/Core/Log.h"
#include "Engine/Scene/Scene.h"
#include "Engine/Scripting/ScriptingSystem.h"

namespace Colossus
{
    namespace
    {
        constexpr float GravityAcceleration = -9.81f;
        constexpr float FixedTimestepSeconds = 1.0f / 60.0f;
        constexpr float MaxFrameDeltaSeconds = 0.25f;

        struct WorldBoxCollider
        {
            UUID EntityId;
            glm::vec3 Min { 0.0f, 0.0f, 0.0f };
            glm::vec3 Max { 0.0f, 0.0f, 0.0f };
        };

        PhysicsSystem::CollisionPairKey MakeCollisionPairKey(UUID first, UUID second)
        {
            const uint64_t firstValue = first.Value();
            const uint64_t secondValue = second.Value();
            return firstValue < secondValue
                ? PhysicsSystem::CollisionPairKey { firstValue, secondValue }
                : PhysicsSystem::CollisionPairKey { secondValue, firstValue };
        }

        bool Intersects(const WorldBoxCollider& left, const WorldBoxCollider& right)
        {
            return left.Min.x <= right.Max.x && left.Max.x >= right.Min.x &&
                left.Min.y <= right.Max.y && left.Max.y >= right.Min.y &&
                left.Min.z <= right.Max.z && left.Max.z >= right.Min.z;
        }
    }

    std::size_t PhysicsSystem::CollisionPairKeyHash::operator()(const CollisionPairKey& pair) const noexcept
    {
        return std::hash<uint64_t> {}(pair.First) ^ (std::hash<uint64_t> {}(pair.Second) << 1);
    }

    void PhysicsSystem::OnInitialize(Application&)
    {
        COLOSSUS_INFO("PhysicsSystem initialized with fixed-timestep simulation.");
    }

    void PhysicsSystem::OnShutdown(Application&)
    {
        m_RuntimeActive = false;
        m_AccumulatorSeconds = 0.0f;
        m_ActiveCollisionPairs.clear();
    }

    void PhysicsSystem::OnRuntimeStart(Scene&)
    {
        m_RuntimeActive = true;
        m_AccumulatorSeconds = 0.0f;
        m_ActiveCollisionPairs.clear();
    }

    void PhysicsSystem::Simulate(Scene& scene, Timestep timestep)
    {
        if (!m_RuntimeActive)
        {
            return;
        }

        m_AccumulatorSeconds += std::min(timestep.GetSeconds(), MaxFrameDeltaSeconds);
        while (m_AccumulatorSeconds >= FixedTimestepSeconds)
        {
            SimulateFixedStep(scene, FixedTimestepSeconds);
            m_AccumulatorSeconds -= FixedTimestepSeconds;
        }
    }

    void PhysicsSystem::SimulateFixedStep(Scene& scene, float fixedSeconds)
    {
        const glm::vec3 gravity { 0.0f, GravityAcceleration, 0.0f };

        for (const UUID id : scene.GetEntityOrder())
        {
            auto* data = scene.TryGetEntityData(id);
            if (data == nullptr || !data->Rigidbody.has_value())
            {
                continue;
            }

            auto& rigidbody = *data->Rigidbody;
            if (!rigidbody.Enabled || !rigidbody.Dynamic)
            {
                continue;
            }

            const glm::vec3 originalTranslation = data->Transform.Translation;
            if (rigidbody.UseGravity)
            {
                rigidbody.Velocity += gravity * fixedSeconds;
            }

            if (HasRigidbodyConstraint(rigidbody.Constraints, RigidbodyConstraints::FreezePositionX))
            {
                rigidbody.Velocity.x = 0.0f;
            }
            if (HasRigidbodyConstraint(rigidbody.Constraints, RigidbodyConstraints::FreezePositionY))
            {
                rigidbody.Velocity.y = 0.0f;
            }
            if (HasRigidbodyConstraint(rigidbody.Constraints, RigidbodyConstraints::FreezePositionZ))
            {
                rigidbody.Velocity.z = 0.0f;
            }

            data->Transform.Translation += rigidbody.Velocity * fixedSeconds;

            if (HasRigidbodyConstraint(rigidbody.Constraints, RigidbodyConstraints::FreezePositionX))
            {
                data->Transform.Translation.x = originalTranslation.x;
            }
            if (HasRigidbodyConstraint(rigidbody.Constraints, RigidbodyConstraints::FreezePositionY))
            {
                data->Transform.Translation.y = originalTranslation.y;
            }
            if (HasRigidbodyConstraint(rigidbody.Constraints, RigidbodyConstraints::FreezePositionZ))
            {
                data->Transform.Translation.z = originalTranslation.z;
            }
        }

        UpdateCollisionEvents(scene);
    }

    void PhysicsSystem::UpdateCollisionEvents(Scene& scene)
    {
        std::vector<WorldBoxCollider> colliders;
        colliders.reserve(scene.GetEntityOrder().size());

        for (const UUID id : scene.GetEntityOrder())
        {
            const auto* data = scene.TryGetEntityData(id);
            if (data == nullptr || !data->BoxCollider.has_value())
            {
                continue;
            }

            const glm::vec3 scaledHalfExtents = glm::abs(data->Transform.Scale) * data->BoxCollider->HalfExtents;
            const glm::vec3 center = data->Transform.Translation + (data->Transform.Scale * data->BoxCollider->Offset);
            colliders.push_back(WorldBoxCollider {
                .EntityId = id,
                .Min = center - scaledHalfExtents,
                .Max = center + scaledHalfExtents
            });
        }

        std::unordered_set<CollisionPairKey, CollisionPairKeyHash> currentPairs;
        currentPairs.reserve(colliders.size() * colliders.size());

        for (std::size_t leftIndex = 0; leftIndex < colliders.size(); ++leftIndex)
        {
            for (std::size_t rightIndex = leftIndex + 1; rightIndex < colliders.size(); ++rightIndex)
            {
                const WorldBoxCollider& left = colliders[leftIndex];
                const WorldBoxCollider& right = colliders[rightIndex];
                if (!Intersects(left, right))
                {
                    continue;
                }

                const CollisionPairKey pair = MakeCollisionPairKey(left.EntityId, right.EntityId);
                currentPairs.insert(pair);
                if (m_ActiveCollisionPairs.contains(pair))
                {
                    continue;
                }

                Application* application = Application::TryGet();
                if (application == nullptr)
                {
                    continue;
                }

                if (auto* scripting = application->GetModuleRegistry().Get<ScriptingSystem>())
                {
                    Entity firstEntity = scene.GetEntity(UUID(pair.First));
                    Entity secondEntity = scene.GetEntity(UUID(pair.Second));
                    scripting->DispatchCollisionEnter(firstEntity, secondEntity);
                    scripting->DispatchCollisionEnter(secondEntity, firstEntity);
                }
            }
        }

        const bool hasExitedPairs = m_ActiveCollisionPairs.size() > currentPairs.size() ||
            std::any_of(m_ActiveCollisionPairs.begin(), m_ActiveCollisionPairs.end(), [&currentPairs](const CollisionPairKey& pair)
            {
                return !currentPairs.contains(pair);
            });

        if (hasExitedPairs)
        {
            Application* application = Application::TryGet();
            if (application != nullptr)
            {
                if (auto* scripting = application->GetModuleRegistry().Get<ScriptingSystem>())
                {
                    for (const CollisionPairKey& pair : m_ActiveCollisionPairs)
                    {
                        if (currentPairs.contains(pair))
                        {
                            continue;
                        }

                        Entity firstEntity = scene.GetEntity(UUID(pair.First));
                        Entity secondEntity = scene.GetEntity(UUID(pair.Second));
                        scripting->DispatchCollisionExit(firstEntity, secondEntity);
                        scripting->DispatchCollisionExit(secondEntity, firstEntity);
                    }
                }
            }
        }

        m_ActiveCollisionPairs = std::move(currentPairs);
    }

    void PhysicsSystem::OnRuntimeStop(Scene&)
    {
        m_RuntimeActive = false;
        m_AccumulatorSeconds = 0.0f;
        m_ActiveCollisionPairs.clear();
    }

    PhysicsSystem::RuntimeStats PhysicsSystem::GetRuntimeStats() const
    {
        return RuntimeStats {
            .ActiveCollisionPairCount = m_ActiveCollisionPairs.size()
        };
    }
}
