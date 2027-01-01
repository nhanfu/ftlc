#include <iostream>
#include <string>
#include <string_view>
#include <vector>
using namespace std;
static vector<string_view> split(string_view s, char c) {
    vector<string_view> out;
    size_t start = 0;
    while (true) {
        size_t p = s.find(c, start);
        if (p == string_view::npos) { out.push_back(s.substr(start)); break; }
        out.push_back(s.substr(start, p - start));
        start = p + 1;
    }
    return out;
}
int main() {
    string line = "alpha,beta,,gamma";
    for (auto f : split(line, ',')) cout << "[" << f << "]";
    cout << "\n";
    string_view v = line;
    v.remove_prefix(6);
    v.remove_suffix(1);
    string back{v};
    back += v.substr(0, 4);
    cout << v << " " << back << " " << (v == "beta,,gamm") << (back != v) << " " << v.find("gam") << " " << v.size() << endl;
    constexpr string_view k = "key";
    cout << k << k.size() << "\n";
}
