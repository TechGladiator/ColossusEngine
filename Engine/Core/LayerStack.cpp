#include "Engine/Core/LayerStack.h"

#include <algorithm>

namespace Colossus
{
    LayerStack::~LayerStack()
    {
        for (const auto& layer : m_Layers)
        {
            layer->OnDetach();
        }
    }

    void LayerStack::PushLayer(const std::shared_ptr<Layer>& layer)
    {
        m_Layers.emplace(m_Layers.begin() + static_cast<std::ptrdiff_t>(m_LayerInsertIndex), layer);
        ++m_LayerInsertIndex;
        layer->OnAttach();
    }

    void LayerStack::PushOverlay(const std::shared_ptr<Layer>& overlay)
    {
        m_Layers.emplace_back(overlay);
        overlay->OnAttach();
    }

    void LayerStack::PopLayer(const std::shared_ptr<Layer>& layer)
    {
        const auto iterator = std::find(m_Layers.begin(), m_Layers.begin() + static_cast<std::ptrdiff_t>(m_LayerInsertIndex), layer);
        if (iterator != m_Layers.begin() + static_cast<std::ptrdiff_t>(m_LayerInsertIndex))
        {
            (*iterator)->OnDetach();
            m_Layers.erase(iterator);
            --m_LayerInsertIndex;
        }
    }

    void LayerStack::PopOverlay(const std::shared_ptr<Layer>& overlay)
    {
        const auto iterator = std::find(m_Layers.begin() + static_cast<std::ptrdiff_t>(m_LayerInsertIndex), m_Layers.end(), overlay);
        if (iterator != m_Layers.end())
        {
            (*iterator)->OnDetach();
            m_Layers.erase(iterator);
        }
    }
}
