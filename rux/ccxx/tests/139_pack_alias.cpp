// a parameter pack handed on as template arguments, through an alias and inside a class template; std::free
#include <cstdio>
#include <cstdlib>
#include <unordered_map>
#include <unordered_set>

struct Worst {
    unsigned long operator()(int) const { return 0; }
};
template <typename T, typename... Hash> using Set = std::unordered_set<T, Hash...>;
template <typename K, typename V, typename... Hash> using Map = std::unordered_map<K, V, Hash...>;

template <class A = int, class B = int> struct Sizes {
    static int total() { return (int)(sizeof(A) * 10 + sizeof(B)); }
};
template <class... H> using Forward = Sizes<H...>;
template <class... H> struct Holder {
    Sizes<H...> s;
    int get() { return s.total(); }
};

using IntSet = Set<int>;

int main() {
    IntSet a;
    Set<int, Worst> b;
    for (int i = 0; i < 20; i++) {
        a.insert(i % 7);
        b.insert(i % 5);
    }
    Map<int, int> m;
    m[3] = 4;
    Map<int, int, Worst> w;
    w[1] = 2;
    w[5] = 6;
    printf("%d %d %d %d\n", (int)a.size(), (int)b.size(), m[3], w[1] + w[5]);
    printf("%d %d %d\n", Forward<>::total(), Forward<char>::total(), Forward<char, short>::total());
    Holder<short, char> h;
    Holder<> none;
    printf("%d %d\n", h.get(), none.get());
    char *heap = (char *)std::malloc(4);
    std::free(heap);
    return 0;
}
