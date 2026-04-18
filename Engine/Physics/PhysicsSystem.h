#pragma once

#include <cstddef>
#include <cstdint>
#include <unordered_set>

#include "Engine/Core/Module.h"

namespace Colossus
{
    class Scene;

    // Lightweight physics facade with fixed-step integration and overlap events.
    class PhysicsSystem final : public EngineModule
    {
    public:
        struct RuntimeStats
        {
            std::size_t ActiveCollisionPairCount = 0;
        };

        struct CollisionPairKey
        {
            uint64_t First = 0;
            uint64_t Second = 0;

            bool operator==(const CollisionPairKey& other) const = default;
        };

        struct CollisionPairKeyHash
        {
            std::size_t operator()(const CollisionPairKey& pair) const noexcept;
        };

        const char* GetName() const override { return "PhysicsSystem"; }
        void OnInitialize(Application&) override;
        void OnShutdown(Application&) override;

        void OnRuntimeStart(Scene& scene);
        void Simulate(Scene& scene, Timestep timestep);
        void OnRuntimeStop(Scene& scene);
        RuntimeStats GetRuntimeStats() const;

    private:
        void SimulateFixedStep(Scene& scene, float fixedSeconds);
        void UpdateCollisionEvents(Scene& scene);

        bool m_RuntimeActive = false;
        float m_AccumulatorSeconds = 0.0f;
        std::unordered_set<CollisionPairKey, CollisionPairKeyHash> m_ActiveCollisionPairs;
    };
}
