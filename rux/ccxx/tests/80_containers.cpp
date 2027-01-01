#include <array>
#include <deque>
#include <iostream>
#include <optional>
#include <queue>
#include <stack>
#include <string>
#include <utility>
struct Job {
    int pri;
    std::string name;
    Job(int p, std::string n) : pri(p), name(n) {}
};
struct ByPri {
    bool operator()(const Job &a, const Job &b) const { return a.pri < b.pri; }
};
static std::optional<int> half(int x) {
    if (x % 2)
        return std::nullopt;
    return x / 2;
}
int main() {
    std::stack<int> s;
    for (int i = 0; i < 20; i++)
        s.push(i);
    s.pop();
    std::cout << s.top() << " " << s.size() << "\n";
    std::queue<std::pair<int, std::string>> q;
    q.push({1, "a"});
    q.emplace(2, "b");
    while (!q.empty()) {
        auto [n, w] = q.front();
        std::cout << n << w << " ";
        q.pop();
    }
    std::cout << "\n";
    std::priority_queue<int> pq;
    std::priority_queue<int, std::vector<int>, std::greater<int>> low;
    for (int x : {5, 1, 9, 3, 7}) {
        pq.push(x);
        low.push(x);
    }
    while (!pq.empty()) {
        std::cout << pq.top() << low.top() << " ";
        pq.pop();
        low.pop();
    }
    std::cout << "\n";
    std::priority_queue<Job, std::vector<Job>, ByPri> jobs;
    jobs.emplace(2, "b");
    jobs.emplace(5, "e");
    jobs.push(Job(3, "c"));
    for (; !jobs.empty(); jobs.pop())
        std::cout << jobs.top().name;
    std::cout << "\n";
    std::deque<int> d = {3, 4};
    d.push_front(2);
    d.push_back(5);
    d.push_front(1);
    for (int x : d)
        std::cout << x;
    d.pop_front();
    d.pop_back();
    std::cout << " " << d.front() << d.back() << d[1] << "\n";
    std::array<int, 5> a = {4, 2, 8};
    a[4] = 1;
    int sum = 0;
    for (int x : a)
        sum += x;
    std::cout << sum << " " << a.size() << " " << a.front() << a.back() << "\n";
    auto h = half(8);
    if (h)
        std::cout << *h << " " << h.value() << " ";
    std::cout << half(3).has_value() << " " << half(5).value_or(-1) << "\n";
    std::optional<std::string> os;
    os = "hey";
    std::cout << os->size() << *os << "\n";
    try {
        std::cout << a.at(9);
    } catch (const std::out_of_range &e) {
        std::cout << e.what() << "\n";
    }
}
