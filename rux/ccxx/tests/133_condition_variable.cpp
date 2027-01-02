// condition_variable: a queue between two threads, and the waits with a time limit
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <mutex>
#include <thread>

static std::mutex m;
static std::condition_variable ready;
static std::condition_variable space;
static int slot = 0;
static bool full = false;
static bool done = false;

void consume(long *sum) {
    for (;;) {
        std::unique_lock<std::mutex> l(m);
        ready.wait(l, [] { return full || done; });
        if (!full)
            return;
        *sum += slot;
        full = false;
        space.notify_one();
    }
}

int main() {
    long sum = 0;
    std::thread c(consume, &sum);
    for (int i = 1; i <= 100; i++) {
        std::unique_lock<std::mutex> l(m);
        while (full)
            space.wait(l);
        slot = i;
        full = true;
        ready.notify_one();
    }
    {
        std::unique_lock<std::mutex> l(m);
        space.wait(l, [] { return !full; });
        done = true;
    }
    ready.notify_all();
    c.join();
    printf("%ld\n", sum);

    std::unique_lock<std::mutex> l(m);
    bool ok = ready.wait_for(l, std::chrono::milliseconds(3), [] { return false; });
    printf("%d %d\n", (int)ok, (int)l.owns_lock());
    std::cv_status s = ready.wait_for(l, std::chrono::milliseconds(2));
    printf("%d\n", (int)(s == std::cv_status::timeout));
    return 0;
}
