#pragma once

namespace myproject::execution_context {

class IsrContext
{
    constexpr IsrContext() noexcept {}
    template<void (*Handler)(IsrContext)> friend void isrEntry();
};

class ThreadContext
{
    constexpr ThreadContext() noexcept {}
    template<void (*Handler)(ThreadContext)> friend void threadEntry(void *);
};

template<void (*Handler)(IsrContext)> void isrEntry()
{
    static_assert(Handler != nullptr, "ISR handler must not be null");
    Handler(IsrContext{});
}

template<void (*Handler)(ThreadContext)> void threadEntry(void *)
{
    static_assert(Handler != nullptr, "Thread handler must not be null");
    Handler(ThreadContext{});
}

}// namespace myproject::execution_context
