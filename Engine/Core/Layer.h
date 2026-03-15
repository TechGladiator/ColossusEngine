#pragma once

#include <string>
#include <utility>

#include "Engine/Core/Events.h"
#include "Engine/Core/Timestep.h"

namespace Colossus
{
    class Layer
    {
    public:
        explicit Layer(std::string debugName)
            : m_DebugName(std::move(debugName))
        {
        }

        virtual ~Layer() = default;

        virtual void OnAttach() {}
        virtual void OnDetach() {}
        virtual void OnUpdate(Timestep) {}
        virtual void OnImGuiRender() {}
        virtual void OnEvent(Event&) {}

        const std::string& GetName() const { return m_DebugName; }

    private:
        std::string m_DebugName;
    };
}
