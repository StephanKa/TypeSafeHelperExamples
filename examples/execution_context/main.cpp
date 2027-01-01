#include <myproject/execution_context.hpp>

namespace {
using myproject::execution_context::IsrContext;
using myproject::execution_context::ThreadContext;

struct Queue
{
    int lastValue = 0;

    void push([[maybe_unused]] ThreadContext context, int value) { lastValue = value; }
    bool tryPush([[maybe_unused]] IsrContext context, int value)
    {
        lastValue = value;
        return true;
    }
};

Queue queue;// NOLINT(cppcoreguidelines-avoid-non-const-global-variables): Shared by the entry-point callbacks.

void onUart(IsrContext context) { static_cast<void>(queue.tryPush(context, 1)); }
void worker(ThreadContext context) { queue.push(context, 2); }
}// namespace

int main()
{
    auto *vectorEntry = &myproject::execution_context::isrEntry<onUart>;
    auto *taskEntry = &myproject::execution_context::threadEntry<worker>;
    vectorEntry();
    if (queue.lastValue != 1) { return 1; }
    taskEntry(nullptr);
    return queue.lastValue == 2 ? 0 : 1;
}
