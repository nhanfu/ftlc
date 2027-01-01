// std::span, and array lengths bound from a parameter of a concrete element type
#include <array>
#include <cstdio>
#include <span>
#include <vector>
template <unsigned long N> int length(int (&)[N]) { return N; }
struct Sized {
    int n;
    template <unsigned long N> Sized(int (&)[N]) : n(N) {}
};
int sum(std::span<const int> s) {
    int t = 0;
    for (int x : s) t += x;
    return t;
}
void bump(std::span<int> s) {
    for (auto &x : s) x += 1;
}
int main() {
    int a[] = {1, 2, 3, 4};
    std::vector<int> v{5, 6, 7};
    std::array<int, 2> ar{8, 9};
    bump(a);
    bump(v);
    printf("%d %d %d\n", sum(a), sum(v), sum(ar));
    std::span<int> s(v);
    printf("%d %d %d %d\n", (int)s.size(), s[0], s.last(2)[0], s.subspan(1).back());
    std::span<int> t(a, 2);
    printf("%d %d\n", (int)t.size_bytes(), t.back());
    Sized z(a);
    printf("%d %d\n", length(a), z.n);
}
