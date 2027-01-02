// `using std::ranges::name;` and then the plain name on a container, as FTLC's common.h does; a member function
// of the same name still wins inside its class.
#include <algorithm>
#include <cstdio>
#include <initializer_list>
#include <string>
#include <vector>
namespace N {
using std::ranges::any_of;
using std::ranges::count_if; using std::ranges::equal;
using std::ranges::find;     using std::ranges::find_if;  using std::ranges::none_of;
using std::ranges::reverse;  using std::ranges::sort;     using std::ranges::stable_sort;
struct Bag {
    std::vector<int> items;
    int find(int x) const { return x + 1; }
    int probe() const { return find(4); }
};
static void run() {
    std::vector<int> v;
    for (int x : {5, 3, 9, 1, 3}) v.push_back(x);
    printf("%d %d ", any_of(v, [](int x) { return x > 8; }), none_of(v, [](int x) { return x > 8; }));
    printf("%ld ", (long)count_if(v, [](int x) { return x == 3; }));
    printf("%ld %d ", (long)(find(v, 9) - v.begin()), *find_if(v, [](int x) { return x < 2; }));
    std::vector<int> w = v;
    printf("%d | ", equal(v, w));
    sort(v);
    for (int x : v) printf("%d", x);
    reverse(w);
    printf(" ");
    for (int x : w) printf("%d", x);
    sort(w, [](int a, int b) { return a > b; });
    printf(" ");
    for (int x : w) printf("%d", x);
    stable_sort(w, [](int a, int b) { return a < b; });
    printf(" ");
    for (int x : w) printf("%d", x);
    Bag b;
    printf(" %d %d\n", b.probe(), equal(v, w));
}
}
int main() { N::run(); return 0; }
