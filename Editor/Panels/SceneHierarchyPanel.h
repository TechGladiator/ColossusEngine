#pragma once

#include "Engine/Core/Base.h"
#include "Engine/Scene/Scene.h"

namespace Colossus::Editor
{
    // Shows scene entities and drives the current editor selection.
    class SceneHierarchyPanel
    {
    public:
        void SetContext(const Ref<Scene>& scene);
        void OnImGuiRender(Entity& selectionContext);

    private:
        Ref<Scene> m_Context;
    };
}
