#include "Engine/Scripting/ScriptingSystem.h"

#include <algorithm>
#include <cmath>

#include "Engine/Core/Log.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    void ScriptingSystem::OnInitialize(Application&)
    {
        RegisterBuiltInBehaviors();
        COLOSSUS_INFO("ScriptingSystem initialized with native behavior registry.");
    }

    void ScriptingSystem::OnShutdown(Application&)
    {
        m_RuntimeActive = false;
        m_ActiveEntities.clear();
    }

    void ScriptingSystem::RegisterBehavior(const std::string& name, NativeScriptBehavior behavior)
    {
        m_Behaviors[name] = std::move(behavior);
    }

    bool ScriptingSystem::HasBehavior(const std::string& name) const
    {
        return m_Behaviors.contains(name);
    }

    std::vector<std::string> ScriptingSystem::GetBehaviorNames() const
    {
        std::vector<std::string> names;
        names.reserve(m_Behaviors.size());
        for (const auto& [name, _] : m_Behaviors)
        {
            names.push_back(name);
        }

        std::sort(names.begin(), names.end());
        return names;
    }

    void ScriptingSystem::OnRuntimeStart(Scene&)
    {
        m_RuntimeActive = true;
        m_ActiveEntities.clear();
    }

    void ScriptingSystem::UpdateScene(Scene& scene, Timestep timestep)
    {
        if (!m_RuntimeActive)
        {
            return;
        }

        for (const UUID id : scene.GetEntityOrder())
        {
            Entity entity = scene.GetEntity(id);
            if (!entity || !entity.NativeScript().has_value())
            {
                continue;
            }

            auto& script = *entity.NativeScript();
            if (!script.Enabled || script.BehaviorName.empty())
            {
                continue;
            }

            const auto iterator = m_Behaviors.find(script.BehaviorName);
            if (iterator == m_Behaviors.end())
            {
                continue;
            }

            if (!m_ActiveEntities.contains(entity.GetUUID()))
            {
                m_ActiveEntities.insert(entity.GetUUID());
                if (iterator->second.OnCreate)
                {
                    iterator->second.OnCreate(entity);
                }
            }

            if (iterator->second.OnUpdate)
            {
                iterator->second.OnUpdate(entity, timestep);
            }
        }
    }

    void ScriptingSystem::OnRuntimeStop(Scene& scene)
    {
        if (!m_RuntimeActive)
        {
            return;
        }

        for (const UUID id : scene.GetEntityOrder())
        {
            Entity entity = scene.GetEntity(id);
            if (!entity || !entity.NativeScript().has_value())
            {
                continue;
            }

            const auto iterator = m_Behaviors.find(entity.NativeScript()->BehaviorName);
            if (iterator != m_Behaviors.end() && iterator->second.OnDestroy && m_ActiveEntities.contains(entity.GetUUID()))
            {
                iterator->second.OnDestroy(entity);
            }
        }

        m_ActiveEntities.clear();
        m_RuntimeActive = false;
    }

    void ScriptingSystem::RegisterBuiltInBehaviors()
    {
        NativeScriptBehavior hoverSpin;
        hoverSpin.OnCreate = [](Entity entity)
        {
            entity.Transform().Translation.y += 0.2f;
        };
        hoverSpin.OnUpdate = [](Entity entity, Timestep timestep)
        {
            entity.Transform().Rotation.y += 1.5f * timestep.GetSeconds();
            entity.Transform().Translation.y += std::sin(entity.Transform().Rotation.y * 2.0f) * 0.4f * timestep.GetSeconds();
        };

        RegisterBehavior("HoverSpin", std::move(hoverSpin));
    }
}
