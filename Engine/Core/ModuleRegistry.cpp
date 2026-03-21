#include "Engine/Core/ModuleRegistry.h"

namespace Colossus
{
    ModuleRegistry::ModuleRegistry(Application& application)
        : m_Application(application)
    {
    }

    void ModuleRegistry::InitializeAll()
    {
        if (m_Initialized)
        {
            return;
        }

        for (const auto& module : m_Modules)
        {
            module->OnInitialize(m_Application);
        }

        m_Initialized = true;
    }

    void ModuleRegistry::UpdateAll(Timestep timestep)
    {
        for (const auto& module : m_Modules)
        {
            module->OnUpdate(m_Application, timestep);
        }
    }

    void ModuleRegistry::ShutdownAll()
    {
        if (!m_Initialized)
        {
            return;
        }

        for (auto iterator = m_Modules.rbegin(); iterator != m_Modules.rend(); ++iterator)
        {
            (*iterator)->OnShutdown(m_Application);
        }

        m_Initialized = false;
    }
}
