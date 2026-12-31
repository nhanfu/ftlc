// a generator that yields in a loop (the counter lives across the suspend point)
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
Gen count_to(int n) {
    for (int i = 0; i < n; ++i) {
        co_yield i;
    }
}
int main() {
    Gen g = count_to(3);
    g.h.resume();
    int v = g.h.promise().value;
    g.h.destroy();
    return v;
}
