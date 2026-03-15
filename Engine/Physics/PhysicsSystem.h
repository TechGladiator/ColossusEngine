#pragma once

namespace Colossus
{
    class PhysicsSystem
    {
    public:
        virtual ~PhysicsSystem() = default;
        virtual void Step(float) {}
    };
}
