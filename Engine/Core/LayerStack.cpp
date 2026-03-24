#include "Core/LayerStack.h"

#include <algorithm>

namespace Colossus
{
    LayerStack::~LayerStack()
    {
        for (Layer* layer : m_Layers)
        {
            layer->OnDetach();
            delete layer;
        }
    }

    void LayerStack::PushLayer(Layer* layer)
    {
        m_Layers.emplace(m_Layers.begin() + static_cast<long long>(m_LayerInsertIndex), layer);
        ++m_LayerInsertIndex;
    }

    void LayerStack::PushOverlay(Layer* overlay)
    {
        m_Layers.emplace_back(overlay);
    }

    void LayerStack::PopLayer(Layer* layer)
    {
        const auto iterator = std::find(m_Layers.begin(), m_Layers.begin() + static_cast<long long>(m_LayerInsertIndex), layer);
        if (iterator != m_Layers.begin() + static_cast<long long>(m_LayerInsertIndex))
        {
            m_Layers.erase(iterator);
            --m_LayerInsertIndex;
        }
    }

    void LayerStack::PopOverlay(Layer* overlay)
    {
        const auto iterator = std::find(m_Layers.begin() + static_cast<long long>(m_LayerInsertIndex), m_Layers.end(), overlay);
        if (iterator != m_Layers.end())
        {
            m_Layers.erase(iterator);
        }
    }
}
