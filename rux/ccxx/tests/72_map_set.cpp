#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
int main() {
    std::map<std::string, int> count;
    std::vector<std::string> words = {"b", "a", "b", "c", "b", "a"};
    for (const auto &w : words)
        count[w]++;
    for (const auto &[w, n] : count)
        std::cout << w << "=" << n << " ";
    std::cout << count.size() << std::endl;
    auto it = count.find("c");
    if (it != count.end())
        std::cout << "found " << it->first << " " << it->second << std::endl;
    count.erase("c");
    std::cout << count.count("c") << count.contains("a") << count.at("a") << std::endl;
    std::map<int, std::string> names = {{2, "two"}, {1, "one"}};
    names.insert({3, "three"});
    auto r = names.insert({1, "uno"});
    std::cout << r.second << " " << names[1] << std::endl;
    for (auto &p : names)
        std::cout << p.first << ":" << p.second << ",";
    std::cout << std::endl;
    std::set<int> s = {5, 1, 4, 1, 5};
    s.insert(3);
    for (int x : s)
        std::cout << x << " ";
    std::cout << s.size() << " " << s.count(4) << " " << *s.begin() << " " << *s.lower_bound(2) << std::endl;
    std::map<std::string, std::vector<int>> groups;
    groups["x"].push_back(1);
    groups["x"].push_back(2);
    groups["y"].push_back(3);
    for (const auto &g : groups) {
        std::cout << g.first << ":";
        for (int v : g.second)
            std::cout << v;
        std::cout << " ";
    }
    std::cout << std::endl;
    return 0;
}
