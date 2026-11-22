#include "Engine/Scripting/ScriptingSystem.h"

#include <algorithm>
#include <cmath>
#include <exception>

#include "Engine/Core/Log.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    namespace
    {
        const NativeScriptField* FindField(const NativeScriptComponent* component, const std::string& name)
        {
            if (component == nullptr)
            {
                return nullptr;
            }

            for (const auto& field : component->Parameters)
            {
                if (field.Name == name)
                {
                    return &field;
                }
            }

            return nullptr;
        }

        LogContext MakeEntityLogContext(Entity entity)
        {
            LogContext context;
            if (entity)
            {
                context.EntityUuid = entity.GetUUID();
                context.EntityTag = entity.Tag().Tag;
            }

            return context;
        }

        void LogScriptError(Entity entity, const std::string& message)
        {
            if (entity)
            {
                COLOSSUS_ERROR_CONTEXT(message, MakeEntityLogContext(entity));
                return;
            }

            COLOSSUS_ERROR(message);
        }
    }

    void NativeScriptInstance::Bind(Entity entity, const NativeScriptComponent& component)
    {
        m_Entity = entity;
        m_Component = &component;
    }

    float NativeScriptInstance::GetFloatParameter(const std::string& name, float defaultValue) const
    {
        const auto* field = FindField(m_Component, name);
        if (field == nullptr)
        {
            return defaultValue;
        }

        if (const auto* value = std::get_if<float>(&field->Value))
        {
            return *value;
        }

        LogScriptError(GetEntity(), "Native Script '" + m_Component->ClassName + "' expected float parameter '" + name + "'.");
        return defaultValue;
    }

    int NativeScriptInstance::GetIntParameter(const std::string& name, int defaultValue) const
    {
        const auto* field = FindField(m_Component, name);
        if (field == nullptr)
        {
            return defaultValue;
        }

        if (const auto* value = std::get_if<int>(&field->Value))
        {
            return *value;
        }

        LogScriptError(GetEntity(), "Native Script '" + m_Component->ClassName + "' expected int parameter '" + name + "'.");
        return defaultValue;
    }

    bool NativeScriptInstance::GetBoolParameter(const std::string& name, bool defaultValue) const
    {
        const auto* field = FindField(m_Component, name);
        if (field == nullptr)
        {
            return defaultValue;
        }

        if (const auto* value = std::get_if<bool>(&field->Value))
        {
            return *value;
        }

        LogScriptError(GetEntity(), "Native Script '" + m_Component->ClassName + "' expected bool parameter '" + name + "'.");
        return defaultValue;
    }

    std::string NativeScriptInstance::GetStringParameter(const std::string& name, std::string defaultValue) const
    {
        const auto* field = FindField(m_Component, name);
        if (field == nullptr)
        {
            return defaultValue;
        }

        if (const auto* value = std::get_if<std::string>(&field->Value))
        {
            return *value;
        }

        LogScriptError(GetEntity(), "Native Script '" + m_Component->ClassName + "' expected string parameter '" + name + "'.");
        return defaultValue;
    }

    class HoverSpinScript final : public NativeScriptInstance
    {
    public:
        void OnCreate() override
        {
            m_BaseY = GetEntity().Transform().Translation.y + 0.2f;
            GetEntity().Transform().Translation.y = m_BaseY;
        }

        void OnUpdate(Timestep timestep) override
        {
            auto& transform = GetEntity().Transform();
            const float rotationSpeed = GetFloatParameter("RotationSpeed", 1.5f);
            const float hoverAmplitude = GetFloatParameter("HoverAmplitude", 0.4f);
            const float hoverFrequency = GetFloatParameter("HoverFrequency", 2.0f);

            transform.Rotation.y += rotationSpeed * timestep.GetSeconds();
            transform.Translation.y = m_BaseY + std::sin(transform.Rotation.y * hoverFrequency) * hoverAmplitude;
        }

    private:
        float m_BaseY = 0.0f;
    };

    void ScriptingSystem::OnInitialize(Application&)
    {
        RegisterBuiltInScripts();
        COLOSSUS_INFO("ScriptingSystem initialized with native script classes.");
    }

    void ScriptingSystem::OnShutdown(Application&)
    {
        m_RuntimeActive = false;
        m_LiveScriptInstanceCount = 0;
        m_LoggedBindingErrors.clear();
    }

    void ScriptingSystem::RegisterScript(const std::string& name, NativeScriptFactory factory)
    {
        m_ScriptFactories[name] = std::move(factory);
    }

    bool ScriptingSystem::HasScript(const std::string& name) const
    {
        return m_ScriptFactories.contains(name);
    }

    std::vector<std::string> ScriptingSystem::GetScriptNames() const
    {
        std::vector<std::string> names;
        names.reserve(m_ScriptFactories.size());
        for (const auto& [name, _] : m_ScriptFactories)
        {
            names.push_back(name);
        }

        std::sort(names.begin(), names.end());
        return names;
    }

    void ScriptingSystem::OnRuntimeStart(Scene& scene)
    {
        m_LoggedBindingErrors.clear();

        // Tear down any stale runtime instances before creating fresh ones.
        // This keeps restart behavior deterministic even if runtime start is
        // invoked repeatedly without an explicit runtime stop in between.
        for (const UUID id : scene.GetEntityOrder())
        {
            DestroyScriptInstance(scene.GetEntity(id));
        }

        m_RuntimeActive = true;
        m_LiveScriptInstanceCount = 0;

        for (const UUID id : scene.GetEntityOrder())
        {
            Entity entity = scene.GetEntity(id);
            if (!entity || !entity.NativeScript().has_value())
            {
                continue;
            }

            auto& script = *entity.NativeScript();
            EnsureScriptInstance(entity, script);
        }
    }

    NativeScriptInstance* ScriptingSystem::CreateScriptInstance(Entity entity, NativeScriptComponent& script)
    {
        if (script.ClassName.empty())
        {
            if (!m_LoggedBindingErrors.contains(entity.GetUUID()))
            {
                LogScriptError(entity, "Entity '" + entity.Tag().Tag + "' has Native Script enabled but no class binding.");
                m_LoggedBindingErrors.insert(entity.GetUUID());
            }
            return nullptr;
        }

        const auto factoryIterator = m_ScriptFactories.find(script.ClassName);
        if (factoryIterator == m_ScriptFactories.end())
        {
            if (!m_LoggedBindingErrors.contains(entity.GetUUID()))
            {
                LogScriptError(entity, "Entity '" + entity.Tag().Tag + "' is bound to missing Native Script class '" + script.ClassName + "'.");
                m_LoggedBindingErrors.insert(entity.GetUUID());
            }
            return nullptr;
        }

        std::unique_ptr<NativeScriptInstance> instance = factoryIterator->second ? factoryIterator->second() : nullptr;
        if (!instance)
        {
            LogScriptError(entity, "Native Script class factory returned null for '" + script.ClassName + "'.");
            return nullptr;
        }

        script.RuntimeInstance = instance.release();
        script.RuntimeInstance->Bind(entity, script);
        ++m_LiveScriptInstanceCount;
        return script.RuntimeInstance;
    }

    NativeScriptInstance* ScriptingSystem::EnsureScriptInstance(Entity entity, NativeScriptComponent& script)
    {
        if (!m_RuntimeActive || !script.Enabled)
        {
            return nullptr;
        }

        if (script.RuntimeInstance != nullptr)
        {
            return script.RuntimeInstance;
        }

        NativeScriptInstance* instance = CreateScriptInstance(entity, script);
        if (instance == nullptr)
        {
            return nullptr;
        }

        try
        {
            instance->OnCreate();
        }
        catch (const std::exception& exception)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnCreate exception: " + std::string(exception.what()));
            --m_LiveScriptInstanceCount;
            delete script.RuntimeInstance;
            script.RuntimeInstance = nullptr;
            return nullptr;
        }
        catch (...)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnCreate failed with unknown exception.");
            --m_LiveScriptInstanceCount;
            delete script.RuntimeInstance;
            script.RuntimeInstance = nullptr;
            return nullptr;
        }

        return script.RuntimeInstance;
    }

    void ScriptingSystem::DestroyScriptInstance(Entity entity)
    {
        if (!entity || !entity.NativeScript().has_value())
        {
            return;
        }

        auto& script = *entity.NativeScript();
        if (script.RuntimeInstance == nullptr)
        {
            return;
        }

        try
        {
            script.RuntimeInstance->OnDestroy();
        }
        catch (const std::exception& exception)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnDestroy exception: " + std::string(exception.what()));
        }
        catch (...)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnDestroy failed with unknown exception.");
        }

        delete script.RuntimeInstance;
        script.RuntimeInstance = nullptr;
        --m_LiveScriptInstanceCount;
    }

    void ScriptingSystem::DispatchCollisionEnter(Entity entity, Entity other)
    {
        if (!m_RuntimeActive || !entity || !entity.NativeScript().has_value())
        {
            return;
        }

        auto& script = *entity.NativeScript();
        NativeScriptInstance* instance = EnsureScriptInstance(entity, script);
        if (instance == nullptr)
        {
            return;
        }

        try
        {
            instance->OnCollisionEnter(other);
        }
        catch (const std::exception& exception)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnCollisionEnter exception: " + std::string(exception.what()));
        }
        catch (...)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnCollisionEnter failed with unknown exception.");
        }
    }

    void ScriptingSystem::DispatchCollisionExit(Entity entity, Entity other)
    {
        if (!m_RuntimeActive || !entity || !entity.NativeScript().has_value())
        {
            return;
        }

        auto& script = *entity.NativeScript();
        NativeScriptInstance* instance = EnsureScriptInstance(entity, script);
        if (instance == nullptr)
        {
            return;
        }

        try
        {
            instance->OnCollisionExit(other);
        }
        catch (const std::exception& exception)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnCollisionExit exception: " + std::string(exception.what()));
        }
        catch (...)
        {
            LogScriptError(entity, "Native Script '" + script.ClassName + "' OnCollisionExit failed with unknown exception.");
        }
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
            if (!script.Enabled)
            {
                DestroyScriptInstance(entity);
                continue;
            }

            NativeScriptInstance* instance = EnsureScriptInstance(entity, script);
            if (instance == nullptr)
            {
                continue;
            }

            try
            {
                instance->OnUpdate(timestep);
            }
            catch (const std::exception& exception)
            {
                LogScriptError(entity, "Native Script '" + script.ClassName + "' OnUpdate exception: " + std::string(exception.what()));
            }
            catch (...)
            {
                LogScriptError(entity, "Native Script '" + script.ClassName + "' OnUpdate failed with unknown exception.");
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
            DestroyScriptInstance(scene.GetEntity(id));
        }

        m_LoggedBindingErrors.clear();
        m_LiveScriptInstanceCount = 0;
        m_RuntimeActive = false;
    }

    void ScriptingSystem::RegisterBuiltInScripts()
    {
        RegisterScript("HoverSpin", []() { return std::make_unique<HoverSpinScript>(); });
    }

    ScriptingSystem::RuntimeStats ScriptingSystem::GetRuntimeStats() const
    {
        return RuntimeStats {
            .LiveScriptInstanceCount = m_LiveScriptInstanceCount
        };
    }
}
