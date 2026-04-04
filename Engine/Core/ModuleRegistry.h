#pragma once

#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <vector>

#include "Engine/Core/Base.h"
#include "Engine/Core/Module.h"

namespace Colossus
{
    class Application;

    // Owns engine modules and provides typed lookup for subsystem access.
    class ModuleRegistry
    {
    public:
        explicit ModuleRegistry(Application& application);
        ~ModuleRegistry() = default;

        template <typename TModule, typename... TArgs>
        TModule& EmplaceModule(TArgs&&... args)
        {
            static_assert(std::is_base_of_v<EngineModule, TModule>, "TModule must derive from EngineModule.");

            auto module = CreateScope<TModule>(std::forward<TArgs>(args)...);
            auto* modulePtr = module.get();

            modulePtr->OnRegister(m_Application);

            m_Modules.emplace_back(std::move(module));
            m_ModuleLookup[typeid(TModule)] = modulePtr;

            if (m_Initialized)
            {
                modulePtr->OnInitialize(m_Application);
            }

            return *modulePtr;
        }

        template <typename TModule>
        TModule* Get()
        {
            if (const auto iterator = m_ModuleLookup.find(typeid(TModule)); iterator != m_ModuleLookup.end())
            {
                return static_cast<TModule*>(iterator->second);
            }

            return nullptr;
        }

        template <typename TModule>
        const TModule* Get() const
        {
            if (const auto iterator = m_ModuleLookup.find(typeid(TModule)); iterator != m_ModuleLookup.end())
            {
                return static_cast<const TModule*>(iterator->second);
            }

            return nullptr;
        }

        void InitializeAll();
        void UpdateAll(Timestep timestep);
        void ShutdownAll();

        const auto& GetModules() const { return m_Modules; }

    private:
        Application& m_Application;
        std::vector<Scope<EngineModule>> m_Modules;
        std::unordered_map<std::type_index, EngineModule*> m_ModuleLookup;
        bool m_Initialized = false;
    };
}
