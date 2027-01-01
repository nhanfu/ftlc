#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <string>
#include <map>
struct P { int x, y; friend std::ostream &operator<<(std::ostream &os, const P &p) { return os << "(" << p.x << "," << p.y << ")"; } };
struct Q { int v; };
std::ostream &operator<<(std::ostream &os, const Q &q) { return os << "Q" << q.v; }
int main() {
    P p{1, 2};
    std::cout << p << " " << Q{3} << std::endl;
    std::vector<std::vector<int>> g(3, std::vector<int>(4, 0));
    g[1][2] = 5;
    for (auto &row : g) {
        for (int x : row)
            std::cout << x;
        std::cout << "\n";
    }
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    pq.push({3, 1});
    pq.push({1, 2});
    pq.push({2, 3});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        std::cout << d << ":" << u << " ";
    }
    std::map<std::string, std::vector<int>> m;
    m["b"].push_back(2);
    m["a"].push_back(1);
    for (const auto &[k, v] : m)
        std::cout << k << v.size() << v[0] << ";";
    std::string s = "ab";
    s += 'c';
    s = s + 'd' + "e";
    std::cout << " " << s << " " << std::to_string(2.5) << std::endl;
    std::function<int(int)> fib = [&](int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); };
    std::cout << fib(15) << '\n';
}
