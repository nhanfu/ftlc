// thread_local: a copy for each thread, built from a constant and destroyed with its thread
#include <cstdio>
#include <cstdlib>
#include <thread>

thread_local int counter = 5;
static thread_local char *scratch = nullptr;
extern thread_local unsigned long floor_mark;
thread_local unsigned long floor_mark = 100;
thread_local int table[4] = {1, 2, 3, 4};

struct Cache {
    int *at;
    int filled;
    constexpr Cache() : at(nullptr), filled(0) {}
    ~Cache() {
        if (at) printf("free %d\n", filled);
        std::free(at);
    }
};
struct Plain {
    int a, b;
};
struct Lexer {
    static inline thread_local Cache cache;
    static inline thread_local int *first = nullptr;
    static thread_local int seen;
};
thread_local int Lexer::seen = 7;

static int next_id() {
    static thread_local int id = 0;
    thread_local Plain pair = {3, 4};
    pair.a++;
    return ++id * 100 + pair.a + pair.b;
}

static void work(int n) {
    for (int i = 0; i < n; i++) {
        counter++;
        floor_mark += 2;
        table[1] += 10;
        Lexer::seen++;
        next_id();
    }
    if (!Lexer::cache.at) Lexer::cache.at = (int *)std::malloc(sizeof(int) * 8);
    Lexer::cache.filled = n;
    scratch = (char *)Lexer::cache.at;
    printf("thread %d %lu %d %d %d %d\n", counter, floor_mark, table[1], Lexer::seen, next_id(), scratch != nullptr);
}

int main() {
    counter = 50;
    next_id();
    std::thread a(work, 2);
    a.join();
    std::thread b(work, 3);
    b.join();
    Lexer::cache.filled = 1;
    printf("main %d %lu %d %d %d %d\n", counter, floor_mark, table[1], Lexer::seen, next_id(), Lexer::first == nullptr);
    return 0;
}
