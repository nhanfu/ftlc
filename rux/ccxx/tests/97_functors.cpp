// Function objects: transparent operators, member template operator(), temporaries given to std::function,
// names through `using namespace` and `::`.
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <functional>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

struct Bigger {
    template <class T, class U> bool operator()(const T &a, const U &b) const { return a > b; }
};
template <class T> struct Holder {
    int which(T) { return 1; }
};
template <> struct Holder<void> {
    template <class A> int which(A) { return 2; }
};
namespace shapes {
struct Add {
    int operator()(int a, int b) const { return a + b; }
};
struct Point {
    int x;
};
template <class T> int width_of(T t) { return t.x; }
}
int twice(int x) { return 2 * x; }

int main() {
    vector<int> v{1, 3, 2};
    sort(v.begin(), v.end(), less<>());
    printf("%d", v[0]);
    sort(v.begin(), v.end(), greater<>{});
    printf("%d", v[0]);
    sort(v.begin(), v.end(), Bigger());
    Bigger g;
    printf(" %d%d%d%d\n", v[0], v[2], (int)g(string("b"), string("a")), (int)g(1.5, 2));

    function<int(int, int)> f = plus<int>(), h{minus<>()}, k = shapes::Add();
    printf("%d %d %d\n", f(1, 2), h(9, 4), k(5, 6));
    printf("%d %d\n", accumulate(v.begin(), v.end(), 0, plus<>()) + minus<>()(10, 3) + negate<int>()(5),
           accumulate(v.begin(), v.end(), 1, multiplies<int>()));
    transform(v.begin(), v.end(), v.begin(), negate<>());
    printf("%d %d\n", v[0], v[2]);

    Holder<void> hv;
    Holder<int> hi;
    shapes::Point p{4};
    printf("%d%d %d\n", hv.which(3), hi.which(1), shapes::width_of(p));

    string s = "abc";
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    int (*fp)(int) = ::twice;
    printf("%s %d %d\n", s.c_str(), fp(4) + ::twice(1), (int)(s.find("zz") == string::npos));
}
