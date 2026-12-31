// a local array and a pointer local live across a suspend point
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
Gen sum_squares(int n) {
    int buf[4] = {1, 2, 3, 4};
    int s = 0;
    for (int i = 0; i < 4; ++i) {
        s += buf[i] * n;
        co_yield s;
    }
}
int main() {
    Gen g = sum_squares(2);
    int total = 0;
    for (int k = 0; k < 4; ++k) {
        g.h.resume();
        total += g.h.promise().value;
    }
    g.h.destroy();
    return total;
}
