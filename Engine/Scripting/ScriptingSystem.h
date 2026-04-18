#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Engine/Core/Module.h"
#include "Engine/Scene/Components.h"
#include "Engine/Scene/Entity.h"
#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    class Scene;

    class NativeScriptInstance
    {
    public:
        virtual ~NativeScriptInstance() = default;

        virtual void OnCreate() {}
        virtual void OnDestroy() {}
        virtual void OnUpdate(Timestep) {}
        virtual void OnCollisionEnter(Entity) {}
        virtual void OnCollisionExit(Entity) {}

    protected:
        float GetFloatParameter(const std::string& name, float defaultValue) const;
        int GetIntParameter(const std::string& name, int defaultValue) const;
        bool GetBoolParameter(const std::string& name, bool defaultValue) const;
        std::string GetStringParameter(const std::string& name, std::string defaultValue) const;

        Entity GetEntity() const { return m_Entity; }

    private:
        friend class ScriptingSystem;
        void Bind(Entity entity, const NativeScriptComponent& component);

        Entity m_Entity;
        const NativeScriptComponent* m_Component = nullptr;
    };

    using NativeScriptFactory = std::function<std::unique_ptr<NativeScriptInstance>()>;

    // Native script registry for C++ gameplay classes keyed by class name.
    class ScriptingSystem final : public EngineModule
    {
    public:
        struct RuntimeStats
        {
            std::size_t LiveScriptInstanceCount = 0;
        };

        const char* GetName() const override { return "ScriptingSystem"; }
        void OnInitialize(Application&) override;
        void OnShutdown(Application&) override;

        void RegisterScript(const std::string& name, NativeScriptFactory factory);
        bool HasScript(const std::string& name) const;
        std::vector<std::string> GetScriptNames() const;

        void OnRuntimeStart(Scene& scene);
        void UpdateScene(Scene& scene, Timestep timestep);
        void OnRuntimeStop(Scene& scene);
        void DispatchCollisionEnter(Entity entity, Entity other);
        void DispatchCollisionExit(Entity entity, Entity other);
        RuntimeStats GetRuntimeStats() const;

    private:
        void RegisterBuiltInScripts();
        void DestroyScriptInstance(Entity entity);
        NativeScriptInstance* CreateScriptInstance(Entity entity, NativeScriptComponent& script);
        NativeScriptInstance* EnsureScriptInstance(Entity entity, NativeScriptComponent& script);

        std::unordered_map<std::string, NativeScriptFactory> m_ScriptFactories;
        std::unordered_set<UUID> m_LoggedBindingErrors;
        bool m_RuntimeActive = false;
        std::size_t m_LiveScriptInstanceCount = 0;
    };
}
