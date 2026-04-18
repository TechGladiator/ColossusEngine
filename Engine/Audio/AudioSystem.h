#pragma once

#include <cstddef>

#include "Engine/Core/Module.h"

namespace Colossus
{
    class Scene;

    // Placeholder audio facade that tracks listener/source state without actual playback yet.
    class AudioSystem final : public EngineModule
    {
    public:
        struct RuntimeStats
        {
            std::size_t ActiveVoiceCount = 0;
        };

        const char* GetName() const override { return "AudioSystem"; }
        void OnInitialize(Application&) override;
        void OnShutdown(Application&) override;

        void OnRuntimeStart(Scene& scene);
        void UpdateScene(Scene& scene, Timestep timestep);
        void OnRuntimeStop(Scene& scene);
        RuntimeStats GetRuntimeStats() const;

    private:
        void RefreshRuntimeStats(const Scene& scene);

        bool m_RuntimeActive = false;
        std::size_t m_ActiveVoiceCount = 0;
    };
}
