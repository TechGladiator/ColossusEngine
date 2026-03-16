#pragma once

namespace Colossus
{
    // Placeholder audio integration interface for future backends.
    class AudioSystem
    {
    public:
        virtual ~AudioSystem() = default;
        virtual void Update(float) {}
    };
}
