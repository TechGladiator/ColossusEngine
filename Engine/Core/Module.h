#pragma once

#include "Engine/Core/Timestep.h"

namespace Colossus
{
    class Application;

    // Common lifecycle contract for future engine subsystems and plugins.
    class EngineModule
    {
    public:
        virtual ~EngineModule() = default;

        virtual const char* GetName() const = 0;
        virtual void OnRegister(Application&) {}
        virtual void OnInitialize(Application&) {}
        virtual void OnUpdate(Application&, Timestep) {}
        virtual void OnShutdown(Application&) {}
    };
}
