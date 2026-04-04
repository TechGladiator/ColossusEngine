#pragma once

#include "Engine/Core/Module.h"

namespace Colossus
{
    class Scene;

    // Placeholder audio facade that tracks listener/source state without actual playback yet.
    class AudioSystem final : public EngineModule
    {
    public:
        const char* GetName() const override { return "AudioSystem"; }
        void OnInitialize(Application&) override;
        void OnShutdown(Application&) override;

        void OnRuntimeStart(Scene& scene);
        void UpdateScene(Scene& scene, Timestep timestep);
        void OnRuntimeStop(Scene& scene);

    private:
        bool m_RuntimeActive = false;
    };
}
