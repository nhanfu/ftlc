extern "C" int printf(const char *fmt, ...);

auto half(double x) { return x / 2; }
auto trail(int x) -> long { return x * 1000000L * 1000; }
template <class T> auto add(T a, T b) { return a + b; }
template <int N> int sum() {
    if constexpr (N == 0) {
        return 0;
    } else if constexpr (N == 1)
        return 1;
    else {
        return N + sum<N - 1>() + sum<N - 2>();
    }
}
template <int N> int fact() {
    if constexpr (N > 1) return N * fact<N - 1>();
    else return 1;
}
constexpr int WIDE = 8;

struct P {
    int v;
    auto twice() const { return v * 2; }
};

int main() {
    P p{4};
    printf("%.2f %d %ld\n", half(3), p.twice(), trail(2));
    printf("%d %.1f\n", add(1, 2), add(1.5, 1.0));
    printf("%d %d\n", sum<6>(), fact<5>());
    if constexpr (WIDE > 4 && sizeof(int) == 4) printf("wide\n");
    else printf("narrow\n");
    return 0;
}
