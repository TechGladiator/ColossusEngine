#pragma once

#include "Engine/Assets/AssetManager.h"
#include "Engine/Scene/Scene.h"

namespace Colossus::Editor
{
    class InspectorPanel
    {
    public:
        void OnImGuiRender(Entity selectionContext, AssetManager& assetManager, UUID selectedAsset);
    };
}
