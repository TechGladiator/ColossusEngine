#pragma once

#include "Core/Layer.h"

namespace Colossus
{
    class ImGuiLayer : public Layer
    {
    public:
        ImGuiLayer();
        ~ImGuiLayer() override = default;

        void OnAttach() override;
        void OnDetach() override;
        void OnEvent(Event& event) override;

        void Begin();
        void End();
        void SetBlockEvents(bool blockEvents) { m_BlockEvents = blockEvents; }

    private:
        void SetDarkThemeColors();

    private:
        bool m_BlockEvents = true;
    };
}
