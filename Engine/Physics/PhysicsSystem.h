#pragma once

#include "Engine/Core/Module.h"

namespace Colossus
{
    class Scene;

    // Minimal physics facade for future backends. Currently integrates velocity and gravity only.
    class PhysicsSystem final : public EngineModule
    {
    public:
        const char* GetName() const override { return "PhysicsSystem"; }
        void OnInitialize(Application&) override;
        void OnShutdown(Application&) override;

        void OnRuntimeStart(Scene& scene);
        void Simulate(Scene& scene, Timestep timestep);
        void OnRuntimeStop(Scene& scene);

    private:
        bool m_RuntimeActive = false;
    };
}
