#include "Engine/Physics/PhysicsSystem.h"
#include "Engine/Scene/Scene.h"
#include "Tests/TestUtils.h"

#include <cmath>

void RunPhysicsSystemTests()
{
    using namespace Colossus;

    Scene scene;
    Entity entity = scene.CreateEntity("Physics Test Entity");
    entity.Rigidbody() = RigidbodyComponent {};
    entity.Rigidbody()->Enabled = true;
    entity.Rigidbody()->Dynamic = true;
    entity.Rigidbody()->UseGravity = false;
    entity.Rigidbody()->Velocity = { 6.0f, 0.0f, 0.0f };

    PhysicsSystem physics;
    physics.OnRuntimeStart(scene);

    physics.Simulate(scene, Timestep(0.01f));
    Require(std::abs(entity.Transform().Translation.x) < 0.0001f, "Physics should not advance before a full fixed step accumulates");

    physics.Simulate(scene, Timestep(0.01f));
    const float expectedFixedStepTranslation = 6.0f * (1.0f / 60.0f);
    Require(std::abs(entity.Transform().Translation.x - expectedFixedStepTranslation) < 0.0001f, "Physics should advance using a single fixed step");

    entity.Transform().Translation = { 0.0f, 5.0f, 0.0f };
    entity.Rigidbody()->Velocity = { 3.0f, -4.0f, 2.0f };
    entity.Rigidbody()->Constraints = RigidbodyConstraints::FreezePositionX | RigidbodyConstraints::FreezePositionY;

    physics.OnRuntimeStart(scene);
    physics.Simulate(scene, Timestep(1.0f / 60.0f));
    Require(std::abs(entity.Transform().Translation.x) < 0.0001f, "Frozen X position should not move during simulation");
    Require(std::abs(entity.Transform().Translation.y - 5.0f) < 0.0001f, "Frozen Y position should not move during simulation");
    Require(entity.Transform().Translation.z > 0.0f, "Unconstrained axes should still integrate");
}
