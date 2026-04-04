#pragma once

#include "Engine/Assets/AssetManager.h"
#include "Engine/Scene/Scene.h"

namespace Colossus::Editor
{
    // Edits components for the currently selected entity.
    class InspectorPanel
    {
    public:
        bool OnImGuiRender(Entity selectionContext, AssetManager& assetManager, UUID selectedAsset, bool allowEditing);
    };
}
