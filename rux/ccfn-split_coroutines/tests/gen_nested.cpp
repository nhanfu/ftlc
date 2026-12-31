// nested loops with a yield in the inner loop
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
Gen grid(int w, int h) {
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            co_yield y * w + x;
        }
    }
}
int main() {
    Gen g = grid(2, 2);
    int total = 0;
    for (int k = 0; k < 4; ++k) {
        g.h.resume();
        total += g.h.promise().value;
    }
    g.h.destroy();
    return total;
}
