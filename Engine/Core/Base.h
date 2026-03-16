#pragma once

#include <memory>
#include <utility>

namespace Colossus
{
    // Unique-ownership smart pointer alias used across engine subsystems.
    template <typename T>
    using Scope = std::unique_ptr<T>;

    template <typename T, typename... TArgs>
    constexpr Scope<T> CreateScope(TArgs&&... args)
    {
        return std::make_unique<T>(std::forward<TArgs>(args)...);
    }

    // Shared-ownership smart pointer alias used for cross-system resources.
    template <typename T>
    using Ref = std::shared_ptr<T>;

    template <typename T, typename... TArgs>
    constexpr Ref<T> CreateRef(TArgs&&... args)
    {
        return std::make_shared<T>(std::forward<TArgs>(args)...);
    }
}
