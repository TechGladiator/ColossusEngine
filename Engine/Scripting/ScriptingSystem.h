#pragma once

namespace Colossus
{
    class ScriptingSystem
    {
    public:
        virtual ~ScriptingSystem() = default;
        virtual void Reload() {}
    };
}
