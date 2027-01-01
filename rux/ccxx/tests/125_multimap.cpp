#include <cstdio>
#include <map>
#include <set>
#include <string>
int main() {
    std::multimap<int, std::string> mm;
    mm.insert({2, "b"}); mm.insert({1, "a"}); mm.insert({2, "c"}); mm.emplace(2, "d"); mm.emplace(0, "z");
    for (auto &[k, s] : mm) printf("%d%s ", k, s.c_str());
    printf("| %zu %zu\n", mm.count(2), mm.size());
    auto r = mm.equal_range(2);
    for (auto it = r.first; it != r.second; ++it) printf("%s", it->second.c_str());
    printf(" %d %d\n", (int)mm.erase(2), (int)mm.size());
    std::multiset<int> ms{5, 1, 5, 3, 5};
    for (int x : ms) printf("%d", x);
    ms.erase(ms.find(5));
    printf(" %zu %zu %d %d", ms.count(5), ms.size(), *ms.begin(), *ms.rbegin());
    printf(" %d\n", (int)ms.erase(5));
    std::multiset<std::string> words;
    words.insert("b"); words.insert("a"); words.insert("b");
    for (auto &w : words) printf("%s", w.c_str());
    printf("\n");
}
