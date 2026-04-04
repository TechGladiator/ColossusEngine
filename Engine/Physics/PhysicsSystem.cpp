#include "Engine/Physics/PhysicsSystem.h"

#include <glm/glm.hpp>

#include "Engine/Core/Log.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    void PhysicsSystem::OnInitialize(Application&)
    {
        COLOSSUS_INFO("PhysicsSystem initialized with placeholder integration.");
    }

    void PhysicsSystem::OnShutdown(Application&)
    {
        m_RuntimeActive = false;
    }

    void PhysicsSystem::OnRuntimeStart(Scene&)
    {
        m_RuntimeActive = true;
    }

    void PhysicsSystem::Simulate(Scene& scene, Timestep timestep)
    {
        if (!m_RuntimeActive)
        {
            return;
        }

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

            if (rigidbody.UseGravity)
            {
                rigidbody.Velocity += glm::vec3(0.0f, -9.81f, 0.0f) * timestep.GetSeconds();
            }

            data->Transform.Translation += rigidbody.Velocity * timestep.GetSeconds();
        }
    }

    void PhysicsSystem::OnRuntimeStop(Scene&)
    {
        m_RuntimeActive = false;
    }
}
