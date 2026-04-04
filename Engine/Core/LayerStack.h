#pragma once

#include <memory>
#include <vector>

#include "Engine/Core/Layer.h"

namespace Colossus
{
    // Ordered list of runtime layers and overlays with lifecycle management.
    class LayerStack
    {
    public:
        LayerStack() = default;
        ~LayerStack();

        void PushLayer(const std::shared_ptr<Layer>& layer);
        void PushOverlay(const std::shared_ptr<Layer>& overlay);
        void PopLayer(const std::shared_ptr<Layer>& layer);
        void PopOverlay(const std::shared_ptr<Layer>& overlay);

        auto begin() { return m_Layers.begin(); }
        auto end() { return m_Layers.end(); }
        auto begin() const { return m_Layers.begin(); }
        auto end() const { return m_Layers.end(); }
        auto rbegin() { return m_Layers.rbegin(); }
        auto rend() { return m_Layers.rend(); }
        auto rbegin() const { return m_Layers.rbegin(); }
        auto rend() const { return m_Layers.rend(); }

    private:
        std::vector<std::shared_ptr<Layer>> m_Layers;
        std::size_t m_LayerInsertIndex = 0;
    };
}
