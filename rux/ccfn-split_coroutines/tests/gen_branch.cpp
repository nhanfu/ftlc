// two yields on different branches, with a local that is live across both
#include <coroutine>
struct Gen {
    struct promise_type {
        int value = 0;
        Gen get_return_object() { return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) { value = v; return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
};
Gen pick(int a, int b) {
    int acc = a * 2;
    if (a > b) {
        co_yield acc;
        acc += b;
    } else {
        co_yield acc + 1;
        acc -= b;
    }
    co_yield acc;
}
int main() {
    Gen g = pick(4, 2);
    g.h.resume();
    int v = g.h.promise().value;
    g.h.resume();
    v += g.h.promise().value;
    g.h.destroy();
    return v;
}
