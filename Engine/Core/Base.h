#pragma once

#include <memory>
#include <utility>

#ifdef _MSC_VER
#define COLOSSUS_DEBUGBREAK() __debugbreak()
#else
#include <csignal>
#define COLOSSUS_DEBUGBREAK() raise(SIGTRAP)
#endif

#define COLOSSUS_BIND_EVENT_FN(fn) [this](auto& event) { return this->fn(event); }

#ifndef NDEBUG
#define COLOSSUS_ASSERT(condition, message) if (!(condition)) { COLOSSUS_CORE_ERROR(message); COLOSSUS_DEBUGBREAK(); }
#else
#define COLOSSUS_ASSERT(condition, message) ((void)0)
#endif

namespace Colossus
{
    template<typename T>
    using Scope = std::unique_ptr<T>;

    template<typename T, typename... Args>
    constexpr Scope<T> CreateScope(Args&&... args)
    {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template<typename T>
    using Ref = std::shared_ptr<T>;

    template<typename T, typename... Args>
    constexpr Ref<T> CreateRef(Args&&... args)
    {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
}
