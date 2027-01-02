// Temporaries of conditionally run operands, classes of a namespace in templates, a loop over an iterator that owns
// memory, several declarators after `auto`, and a static constant named through an object.
#include <algorithm>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

struct Loud {
    int v;
    Loud(int v) : v(v) { printf("make %d\n", v); }
    ~Loud() { printf("drop %d\n", v); }
    int get() const { return v; }
    bool positive() const { return v > 0; }
};
static Loud loud(int v) { return Loud(v); }
static std::string word(int k) { return std::string("w") + std::to_string(k); }

namespace app {
struct Item {
    std::string name;
    int rank;
    bool operator<(const Item &o) const { return rank < o.rank; }
};
inline int sorted_first() {
    std::vector<Item> items;
    items.push_back(Item{"b", 2});
    items.push_back(Item{"a", 1});
    std::sort(items.begin(), items.end());
    for (const Item &item : items)
        printf("%s ", item.name.c_str());
    printf("\n");
    return items.size() ? items[0].rank : 0;
}
}

struct Range {
    std::vector<int> v;
    Range() { v.push_back(3), v.push_back(4); }
    struct It {
        const std::vector<int> *v;
        size_t i;
        ~It() {}
        int operator*() const { return (*v)[i]; }
        It &operator++() {
            ++i;
            return *this;
        }
        bool operator!=(const It &o) const { return i != o.i; }
    };
    It begin() const { return It{&v, 0}; }
    It end() const { return It{&v, v.size()}; }
};

int main() {
    for (int e = 0; e < 2; e++) {
        bool both = e && loud(1).positive();
        bool either = e || loud(2).positive();
        int pick = e ? loud(3).get() : 0;
        int other = e ? loud(4).v : loud(5).v;
        printf("%d %d %d %d\n", both, either, pick, other);
        std::string text = e ? word(6) + "x" : std::string("c");
        printf("%s %d\n", text.c_str(), e && word(7) == "w7");
    }
    printf("%d\n", app::sorted_first());
    Range r;
    for (int x : r)
        printf("%d ", x);
    std::string_view def = "f(a)";
    auto open = def.find('('), close = def.find(')');
    printf("\n%d %d\n", (int)(close - open), open == def.npos);
    return 0;
}
