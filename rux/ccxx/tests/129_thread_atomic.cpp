// std::thread, this_thread and atomic
#include <atomic>
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>
#include <utility>
#include <vector>

static std::atomic<int> hits(0);

void add(int n, long *out) {
    for (int i = 0; i < n; i++)
        hits.fetch_add(1);
    *out = n * 2L;
}

struct Pod {
    int a, b;
};

int main() {
    long r1 = 0, r2 = 0;
    std::thread a(add, 1000, &r1);
    std::thread b(add, 2000, &r2);
    a.join();
    b.join();
    printf("%d %ld %ld %d\n", hits.load(), r1, r2, (int)a.joinable());

    std::atomic<long> sum(0);
    std::vector<std::thread> pool;
    for (int t = 0; t < 4; t++)
        pool.push_back(std::thread([&sum, t] {
            for (int i = 0; i < 500; i++)
                sum += i + t;
        }));
    for (auto &th : pool)
        th.join();
    printf("%ld\n", (long)sum);

    std::string word = "moved";
    std::thread c([word] { printf("in %s\n", word.c_str()); });
    std::thread d(std::move(c));
    printf("%d %d %d\n", (int)c.joinable(), (int)d.joinable(), (int)(d.get_id() == std::this_thread::get_id()));
    d.join();

    std::atomic<bool> ready(false);
    int data = 0;
    std::thread prod([&] {
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
        data = 42;
        ready.store(true, std::memory_order_release);
    });
    while (!ready.load(std::memory_order_acquire))
        std::this_thread::yield();
    printf("%d\n", data);
    prod.join();

    std::atomic<int> x(5);
    int e = 4;
    bool ok = x.compare_exchange_strong(e, 9);
    printf("%d %d %d\n", (int)ok, e, x.load());
    ok = x.compare_exchange_weak(e, 9);
    printf("%d %d %d\n", (int)ok, e, x.load());
    int old = x.exchange(3);
    x++;
    ++x;
    x -= 2;
    printf("%d %d %d %d\n", old, x.load(), x.fetch_or(8), (int)x);

    int arr[4] = {10, 20, 30, 40};
    std::atomic<int *> p(arr);
    p.fetch_add(2);
    ++p;
    printf("%d %d\n", *p.load(), *(p.fetch_sub(3) - 1));

    std::atomic_flag f;
    bool was = f.test_and_set();
    printf("%d %d", (int)was, (int)f.test_and_set());
    f.clear();
    printf(" %d\n", (int)f.test_and_set());

    std::atomic<double> dd(1.5);
    dd.store(2.25);
    std::atomic<Pod> pod(Pod{1, 2});
    Pod q = pod.exchange(Pod{3, 4});
    printf("%g %d %d %d\n", dd.load(), q.a, q.b, pod.load().b);
    printf("%d\n", (int)(std::thread::hardware_concurrency() >= 1));
    return 0;
}
