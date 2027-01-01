#pragma once

namespace myproject::execution_context {

class IsrContext
{
    constexpr IsrContext() noexcept {}// NOLINT(modernize-use-equals-default): Prevent aggregate initialization before C++20.
    template<void (*Handler)(IsrContext context)> friend void isrEntry();
};

class ThreadContext
{
    constexpr ThreadContext() noexcept {}// NOLINT(modernize-use-equals-default): Prevent aggregate initialization before C++20.
    template<void (*Handler)(ThreadContext context)> friend void threadEntry(void *context);
};

template<void (*Handler)(IsrContext context)> void isrEntry()
{
    static_assert(Handler != nullptr, "ISR handler must not be null");
    Handler(IsrContext{});
}

template<void (*Handler)(ThreadContext context)> void threadEntry([[maybe_unused]] void *context)
{
    static_assert(Handler != nullptr, "Thread handler must not be null");
    Handler(ThreadContext{});
}

}// namespace myproject::execution_context
