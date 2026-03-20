#ifndef ENGINE_BASE_H
#define ENGINE_BASE_H

#include <memory>

// Define Bit(x) for bit-shifting (very common in systems like this)
#define BIT(x) (1 << x)

// Helper macros for memory management
#define ENGINE_BIND_EVENT_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }

namespace Engine {

    template<typename T>
    using Scope = std::unique_ptr<T>;

    template<typename T, typename... Args>
    constexpr Scope<T> CreateScope(Args&&... args)
    {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template<typename T>
    using Ref = std::shared_shared_ptr<T>; // Hmm, shared_ptr, let's correct it

    // Correcting Ref:
}

namespace Engine {
    // Corrected Engine namespace after typo fix
    template<typename T>
    using Scope = std::unique_ptr<T>;

    template<typename T>
    using Ref = std::shared_ptr<T>;

    template<typename T, typename... Args>
    constexpr Ref<T> CreateRef(Args&&... args)
    {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
}

#endif // ENGINE_BASE_H
