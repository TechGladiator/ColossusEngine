#pragma once

namespace Colossus
{
    // Placeholder scripting integration interface for hot-reload flows.
    class ScriptingSystem
    {
    public:
        virtual ~ScriptingSystem() = default;
        virtual void Reload() {}
    };
}
