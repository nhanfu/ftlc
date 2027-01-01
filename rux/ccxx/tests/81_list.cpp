#include <cstdio>
#include <list>
#include <string>
static void show(const std::list<int> &l) {
    for (int x : l)
        printf("%d,", x);
    printf(" %d\n", (int)l.size());
}
int main() {
    std::list<int> l = {5, 3, 9, 3, 1, 7, 2, 8};
    l.push_front(4);
    l.push_back(6);
    show(l);
    l.sort();
    show(l);
    l.unique();
    l.reverse();
    show(l);
    l.remove_if([](int x) { return x % 2 == 0; });
    show(l);
    for (auto it = l.begin(); it != l.end();) {
        if (*it == 5)
            it = l.erase(it);
        else
            ++it;
    }
    auto it = l.begin();
    ++it;
    l.insert(it, 100);
    show(l);
    std::list<std::string> names = {"b", "a"};
    std::list<std::string> other = names;
    other.sort();
    names.pop_back();
    printf("%s %s %s\n", names.front().c_str(), other.front().c_str(), other.back().c_str());
}
