#pragma once

#include "Engine/Scene/Scene.h"

namespace Colossus::Editor
{
    class InspectorPanel
    {
    public:
        void OnImGuiRender(Entity selectionContext);
    };
}
