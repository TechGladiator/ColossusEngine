#include "Engine/Utilities/UUID.h"

#include <random>

namespace Colossus
{
    static std::random_device s_RandomDevice;
    static std::mt19937_64 s_Engine(s_RandomDevice());
    static std::uniform_int_distribution<uint64_t> s_Distribution;

    UUID::UUID()
        : m_Value(s_Distribution(s_Engine))
    {
    }

    UUID::UUID(uint64_t value)
        : m_Value(value)
    {
    }
}
