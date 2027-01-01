#include <catch2/catch_all.hpp>
#include <myproject/execution_context.hpp>
#include <type_traits>

namespace {
using myproject::execution_context::IsrContext;
using myproject::execution_context::ThreadContext;

struct Queue
{
    void push([[maybe_unused]] ThreadContext context, [[maybe_unused]] int value) {}
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static): Tests a member function pointer.
    bool tryPush([[maybe_unused]] IsrContext context, [[maybe_unused]] int value) { return true; }
};

static_assert(!std::is_default_constructible_v<IsrContext>);
static_assert(!std::is_default_constructible_v<ThreadContext>);
static_assert(!std::is_aggregate_v<IsrContext>);
static_assert(!std::is_aggregate_v<ThreadContext>);
static_assert(!std::is_convertible_v<IsrContext, ThreadContext>);
static_assert(!std::is_convertible_v<ThreadContext, IsrContext>);
static_assert(std::is_invocable_v<decltype(&Queue::push), Queue &, ThreadContext, int>);
static_assert(!std::is_invocable_v<decltype(&Queue::push), Queue &, IsrContext, int>);
static_assert(std::is_invocable_v<decltype(&Queue::tryPush), Queue &, IsrContext, int>);
static_assert(!std::is_invocable_v<decltype(&Queue::tryPush), Queue &, ThreadContext, int>);

int isrCalls = 0;// NOLINT(cppcoreguidelines-avoid-non-const-global-variables): Shared with the ISR callback.
int threadCalls = 0;// NOLINT(cppcoreguidelines-avoid-non-const-global-variables): Shared with the thread callback.

void onInterrupt([[maybe_unused]] IsrContext context) { ++isrCalls; }
void onThread([[maybe_unused]] ThreadContext context) { ++threadCalls; }
}// namespace

TEST_CASE("Execution context entry wrappers invoke their handlers", "[execution_context]")
{
    isrCalls = 0;
    threadCalls = 0;
    auto *vectorEntry = &myproject::execution_context::isrEntry<onInterrupt>;
    auto *taskEntry = &myproject::execution_context::threadEntry<onThread>;
    vectorEntry();
    taskEntry(nullptr);
    REQUIRE(isrCalls == 1);
    REQUIRE(threadCalls == 1);
}
