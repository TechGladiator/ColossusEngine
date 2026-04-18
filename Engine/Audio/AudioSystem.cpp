#include "Engine/Audio/AudioSystem.h"

#include "Engine/Core/Log.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    void AudioSystem::OnInitialize(Application&)
    {
        COLOSSUS_INFO("AudioSystem initialized with stub backend.");
    }

    void AudioSystem::OnShutdown(Application&)
    {
        m_RuntimeActive = false;
        m_ActiveVoiceCount = 0;
    }

    void AudioSystem::OnRuntimeStart(Scene& scene)
    {
        m_RuntimeActive = true;

        for (const UUID id : scene.GetEntityOrder())
        {
            auto* data = scene.TryGetEntityData(id);
            if (data != nullptr && data->AudioSource.has_value() && data->AudioSource->PlayOnStart)
            {
                data->AudioSource->SimulatedPlaying = true;
            }
        }

        RefreshRuntimeStats(scene);
    }

    void AudioSystem::UpdateScene(Scene& scene, Timestep)
    {
        if (!m_RuntimeActive)
        {
            return;
        }

        for (const UUID id : scene.GetEntityOrder())
        {
            auto* data = scene.TryGetEntityData(id);
            if (data == nullptr || !data->AudioSource.has_value())
            {
                continue;
            }

            if (!data->AudioSource->Enabled || data->AudioSource->Muted)
            {
                data->AudioSource->SimulatedPlaying = false;
            }
        }

        RefreshRuntimeStats(scene);
    }

    void AudioSystem::OnRuntimeStop(Scene& scene)
    {
        m_RuntimeActive = false;

        for (const UUID id : scene.GetEntityOrder())
        {
            auto* data = scene.TryGetEntityData(id);
            if (data != nullptr && data->AudioSource.has_value())
            {
                data->AudioSource->SimulatedPlaying = false;
            }
        }

        m_ActiveVoiceCount = 0;
    }

    void AudioSystem::RefreshRuntimeStats(const Scene& scene)
    {
        m_ActiveVoiceCount = 0;
        for (const UUID id : scene.GetEntityOrder())
        {
            const auto* data = scene.TryGetEntityData(id);
            if (data != nullptr && data->AudioSource.has_value() && data->AudioSource->SimulatedPlaying)
            {
                ++m_ActiveVoiceCount;
            }
        }
    }

    AudioSystem::RuntimeStats AudioSystem::GetRuntimeStats() const
    {
        return RuntimeStats {
            .ActiveVoiceCount = m_ActiveVoiceCount
        };
    }
}
