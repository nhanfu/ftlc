#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>
#include <climits>
enum class Color : unsigned char { Red, Green = 5, Blue };
const char *name(Color c) {
    switch (c) {
    case Color::Red: return "red";
    case Color::Green: return "green";
    default: return "blue";
    }
}
struct Vec {
    double x, y;
    Vec operator+(const Vec &o) const { return {x + o.x, y + o.y}; }
    Vec &operator+=(const Vec &o) { x += o.x; y += o.y; return *this; }
    friend bool operator<(const Vec &a, const Vec &b) { return a.x < b.x; }
};
int main() {
    Vec v{1, 2}, w{3, 4};
    v += w;
    Vec u = v + w;
    std::vector<Vec> vs = {u, v, w};
    std::sort(vs.begin(), vs.end());
    for (const auto &p : vs)
        printf("%g,%g ", p.x, p.y);
    printf("%s %s %d\n", name(Color::Green), name(Color::Blue), static_cast<int>(Color::Blue));
    std::string line = "hello world from rux";
    size_t pos = 0, next;
    std::vector<std::string> words;
    while ((next = line.find(' ', pos)) != std::string::npos) {
        words.push_back(line.substr(pos, next - pos));
        pos = next + 1;
    }
    words.push_back(line.substr(pos));
    for (auto &wd : words)
        std::reverse(wd.begin(), wd.end());
    for (size_t i = 0; i < words.size(); ++i)
        printf("[%s]", words[i].c_str());
    auto mm = std::minmax_element(vs.begin(), vs.end());
    printf(" %g %g\n", mm.first->x, mm.second->x);
    std::string num = std::to_string(1234) + std::to_string(-5);
    printf("%s %d %ld %d\n", num.c_str(), std::stoi("42") + 1, std::stol("-7"), INT_MAX);
    std::pair<int, std::string> pr = {3, "z"};
    printf("%d %s %d\n", pr.first, pr.second.c_str(), (int)std::count(line.begin(), line.end(), 'o'));
}
