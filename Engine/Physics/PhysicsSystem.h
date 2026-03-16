#pragma once

namespace Colossus
{
    // Placeholder physics integration interface for future backends.
    class PhysicsSystem
    {
    public:
        virtual ~PhysicsSystem() = default;
        virtual void Step(float) {}
    };
}
