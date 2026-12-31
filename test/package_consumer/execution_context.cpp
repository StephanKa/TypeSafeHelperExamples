#include <myproject/execution_context.hpp>
#include <type_traits>

using myproject::execution_context::IsrContext;
using myproject::execution_context::ThreadContext;

static_assert(!std::is_default_constructible_v<IsrContext>);
static_assert(!std::is_default_constructible_v<ThreadContext>);
static_assert(!std::is_convertible_v<IsrContext, ThreadContext>);

namespace {
int calls = 0;
void onInterrupt(IsrContext) { ++calls; }
void onThread(ThreadContext) { ++calls; }
}// namespace

int main()
{
    myproject::execution_context::isrEntry<onInterrupt>();
    myproject::execution_context::threadEntry<onThread>(nullptr);
    return calls == 2 ? 0 : 1;
}
