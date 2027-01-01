#include <algorithm>
#include <array>
#include <cstdio>
#include <string>
#include <vector>
int main() {
    std::vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6};
    for (auto it = v.rbegin(); it != v.rend(); ++it)
        printf("%d", *it);
    std::sort(v.rbegin(), v.rend());
    printf(" %d %d\n", v[0], v.back());
    std::string s = "hello, world";
    std::string r(s.rbegin(), s.rend());
    printf("%s %zu %zu %zu %zu\n", r.c_str(), s.rfind("o"), s.find_first_of("ol"), s.find_last_of("ol"), s.find_first_not_of("helo"));
    s.erase(5, 1);
    s.insert(0, ">> ");
    s.replace(3, 5, "HELLO");
    printf("%s %d%d\n", s.c_str(), s.starts_with(">>"), s.ends_with("ld"));
    s.erase(s.begin());
    printf("%s|%s|%s\n", s.c_str(), std::to_string(7u).c_str(), std::to_string(-9000000000LL).c_str());
    std::array<int, 3> a = {1, 2, 3};
    printf("%d %lld\n", *a.rbegin(), std::stoll("123456789012"));
}
#include <map>
#include <set>
struct Trees {
    Trees() {
        std::set<int> s = {5, 2, 8};
        printf("%d", *s.rbegin());
        for (auto it = s.rbegin(); it != s.rend(); ++it)
            printf(" %d", *it);
        std::map<std::string, int> m = {{"a", 1}, {"c", 3}, {"b", 2}};
        for (auto it = m.rbegin(); it != m.rend(); ++it)
            printf(" %s=%d", it->first.c_str(), it->second);
        printf("\n");
    }
} trees;
