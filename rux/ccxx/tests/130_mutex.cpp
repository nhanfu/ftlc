// mutex, the lock classes and call_once
#include <cstdio>
#include <mutex>
#include <thread>

static std::mutex m;
static std::mutex m2;
static std::recursive_mutex rm;
static std::once_flag once;
static long total = 0;

void work(int n) {
    std::call_once(once, [] { printf("once\n"); });
    for (int i = 0; i < n; i++) {
        std::lock_guard<std::mutex> g(m);
        total++;
    }
    for (int i = 0; i < n; i++) {
        std::unique_lock<std::mutex> l(m);
        total += 2;
        l.unlock();
        l.lock();
        total += 1;
    }
}

int deep(int d) {
    std::lock_guard<std::recursive_mutex> g(rm);
    return d ? deep(d - 1) + 1 : 0;
}

int main() {
    std::thread a(work, 2000);
    std::thread b(work, 3000);
    a.join();
    b.join();
    printf("%ld %d\n", total, deep(5));
    std::unique_lock<std::mutex> l(m, std::defer_lock);
    printf("%d", (int)l.owns_lock());
    l.lock();
    printf(" %d", (int)l.owns_lock());
    std::unique_lock<std::mutex> l2(std::move(l));
    printf(" %d %d\n", (int)l.owns_lock(), (int)l2.owns_lock());
    l2.unlock();
    {
        std::scoped_lock<std::mutex, std::mutex> both(m, m2);
        printf("both\n");
    }
    printf("%d %d\n", (int)m.try_lock(), (int)m2.try_lock());
    m.unlock();
    m2.unlock();
    return 0;
}
