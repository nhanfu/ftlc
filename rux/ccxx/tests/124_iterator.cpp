#include <algorithm>
#include <array>
#include <cctype>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
enum class Color { Red, Green, Blue };
const char *nm(Color c) {
    switch (c) {
    case Color::Red: return "R";
    case Color::Green: return "G";
    default: return "B";
    }
}
struct V2 {
    int x = 0, y = 0;
    V2 operator+(const V2 &o) const { return {x + o.x, y + o.y}; }
    V2 &operator+=(const V2 &o) { x += o.x; y += o.y; return *this; }
    friend ostream &operator<<(ostream &os, const V2 &v) { return os << "(" << v.x << "," << v.y << ")"; }
};
template <int N> struct Buf {
    array<int, N> a{};
    int sum() const { return accumulate(a.begin(), a.end(), 0); }
};
int main() {
    cout << nm(Color::Green) << nm(Color::Blue) << "\n";
    V2 a{1, 2}, b{3, 4};
    V2 c = a + b;
    c += a;
    cout << c << " " << a + a << "\n";
    Buf<5> buf;
    iota(buf.a.begin(), buf.a.end(), 1);
    cout << buf.sum() << " " << buf.a.size() << "\n";
    vector<int> v{1, 2, 3, 4, 5, 6, 7};
    vector<int> out;
    transform(v.begin(), v.end(), back_inserter(out), [](int x) { return x * x; });
    out.erase(remove_if(out.begin(), out.end(), [](int x) { return x % 2 == 0; }), out.end());
    for (int x : out) cout << x << " ";
    cout << "\n";
    function<int(int)> fib = [&](int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); };
    cout << fib(15) << "\n";
    istringstream in("one two  three\nfour,five");
    string w;
    getline(in, w);
    istringstream ws(w);
    while (ws >> w) { transform(w.begin(), w.end(), w.begin(), [](char ch) { return toupper(ch); }); cout << w << ";"; }
    while (getline(in, w, ',')) cout << "[" << w << "]";
    cout << "\n";
    multimap<int, string> mm;
    mm.insert({2, "b"}); mm.insert({1, "a"}); mm.insert({2, "c"});
    for (auto &[k, s] : mm) cout << k << s;
    cout << " " << mm.count(2) << "\n";
    set<string> seen;
    for (auto s : {"x", "y", "x", "z"}) if (!seen.insert(s).second) cout << "dup " << s << " ";
    cout << seen.size() << " " << (bool)isdigit('5') << " " << (bool)isalpha('a') << "\n";
    vector<pair<int, int>> pv{{2, 1}, {1, 2}, {2, 0}, {1, 1}};
    stable_sort(pv.begin(), pv.end(), [](auto &x, auto &y) { return x.first < y.first; });
    for (auto &p : pv) cout << p.first << p.second << " ";
    cout << "\n";
    auto [mn, mx] = minmax_element(v.begin(), v.end());
    cout << *mn << *mx << " " << distance(v.begin(), mx) << " " << clamp(10, 0, 5) << " " << gcd(48, 18) << lcm(4, 6) << "\n";
}
