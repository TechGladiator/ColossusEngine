#pragma once

#include <cstdint>
#include <functional>

namespace Colossus
{
    class UUID
    {
    public:
        UUID();
        explicit UUID(uint64_t value);

        operator uint64_t() const { return m_UUID; }
        uint64_t Value() const { return m_UUID; }

    private:
        uint64_t m_UUID = 0;
    };
}

namespace std
{
    template<>
    struct hash<Colossus::UUID>
    {
        std::size_t operator()(const Colossus::UUID& uuid) const noexcept
        {
            return hash<uint64_t>()(static_cast<uint64_t>(uuid));
        }
    };
}
