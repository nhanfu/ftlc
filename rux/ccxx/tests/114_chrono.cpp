// std::chrono durations, duration_cast, clocks, and qualified names through typedefs
#include <chrono>
#include <cstdio>
#include <ratio>

struct Box {
    typedef long rep;
    typedef std::milli period;
};
typedef Box Alias;

template <class B> long scaled(double x) {
    return (typename B::rep)(x * B::period::den);
}

int main() {
    using namespace std::chrono;
    auto t0 = steady_clock::now();
    long s = 0;
    for (int i = 0; i < 1000; i++) s += i;
    auto t1 = steady_clock::now();
    auto us = duration_cast<microseconds>(t1 - t0).count();
    printf("%ld %d %d\n", s, us >= 0, t1 >= t0);
    milliseconds ms(1500);
    printf("%ld %ld\n", (long)ms.count(), (long)duration_cast<seconds>(ms).count());
    seconds two(2);
    milliseconds both = milliseconds(250) + milliseconds(750);
    printf("%ld %ld %d\n", (long)both.count(), (long)duration_cast<milliseconds>(two).count(), both < ms);
    duration<double> d = ms;
    duration<double, std::milli> fine = two;
    printf("%.2f %.1f\n", d.count(), fine.count());
    nanoseconds spent = t1 - t0;
    printf("%d %d\n", spent.count() >= 0, system_clock::to_time_t(system_clock::now()) > 1000000);
    printf("%ld %ld %ld\n", scaled<Alias>(1.5), Alias::period::den, Box::rep(2.5));
}
