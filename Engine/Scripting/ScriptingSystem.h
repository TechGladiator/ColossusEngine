#pragma once

#include <functional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Engine/Core/Module.h"
#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    class Entity;
    class Scene;

    struct NativeScriptBehavior
    {
        std::function<void(Entity)> OnCreate;
        std::function<void(Entity, Timestep)> OnUpdate;
        std::function<void(Entity)> OnDestroy;
    };

    // Minimal native script registry for C++ gameplay behaviors keyed by string name.
    class ScriptingSystem final : public EngineModule
    {
    public:
        const char* GetName() const override { return "ScriptingSystem"; }
        void OnInitialize(Application&) override;
        void OnShutdown(Application&) override;

        void RegisterBehavior(const std::string& name, NativeScriptBehavior behavior);
        bool HasBehavior(const std::string& name) const;
        std::vector<std::string> GetBehaviorNames() const;

        void OnRuntimeStart(Scene& scene);
        void UpdateScene(Scene& scene, Timestep timestep);
        void OnRuntimeStop(Scene& scene);

    private:
        void RegisterBuiltInBehaviors();

        std::unordered_map<std::string, NativeScriptBehavior> m_Behaviors;
        std::unordered_set<UUID> m_ActiveEntities;
        bool m_RuntimeActive = false;
    };
}
