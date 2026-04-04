#pragma once

#include <compare>
#include <cstdint>
#include <functional>

namespace Colossus
{
    // Thin strongly-typed wrapper around a 64-bit unique identifier.
    class UUID
    {
    public:
        UUID();
        explicit UUID(uint64_t value);

        operator uint64_t() const { return m_Value; }
        uint64_t Value() const { return m_Value; }

        auto operator<=>(const UUID&) const = default;

    private:
        uint64_t m_Value = 0;
    };
}

namespace std
{
    template <>
    struct hash<Colossus::UUID>
    {
        size_t operator()(const Colossus::UUID& uuid) const noexcept
        {
            return hash<uint64_t>()(uuid.Value());
        }
    };
}
