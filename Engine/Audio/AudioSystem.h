#pragma once

namespace Colossus
{
    class AudioSystem
    {
    public:
        virtual ~AudioSystem() = default;
        virtual void Update(float) {}
    };
}
