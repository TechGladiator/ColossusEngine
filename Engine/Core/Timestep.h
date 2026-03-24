#pragma once

namespace Colossus
{
    class Timestep
    {
    public:
        Timestep() = default;
        explicit Timestep(float timeSeconds)
            : m_Time(timeSeconds)
        {
        }

        operator float() const { return m_Time; }
        float GetSeconds() const { return m_Time; }
        float GetMilliseconds() const { return m_Time * 1000.0f; }

    private:
        float m_Time = 0.0f;
    };
}
