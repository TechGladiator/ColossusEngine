#pragma once

#include "Engine/Core/Base.h"
#include "Engine/Scene/Scene.h"

namespace Colossus::Editor
{
    struct SceneHierarchyResult
    {
        bool SceneModified = false;
    };

    // Shows scene entities and drives the current editor selection.
    class SceneHierarchyPanel
    {
    public:
        void SetContext(const Ref<Scene>& scene);
        SceneHierarchyResult OnImGuiRender(Entity& selectionContext, bool allowEditing);

    private:
        Ref<Scene> m_Context;
        char m_FilterBuffer[128] {};
    };
}
