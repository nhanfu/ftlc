#include <algorithm>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
struct Item {
    int id;
    Item(int i) : id(i) { printf("make%d ", id); }
    Item(const Item &o) : id(o.id) { printf("copy%d ", id); }
    Item(Item &&o) noexcept : id(o.id) { printf("move%d ", id); o.id = -1; }
    ~Item() { printf("drop%d ", id); }
};
struct Point {
    int x, y;
};
static void show(const vector<int> &v) {
    for (size_t i = 0; i < v.size(); ++i)
        printf("%d,", v[i]);
    printf(" (%zu)\n", v.size());
}
int main() {
    vector<int> a{5, 2, 9, 1};
    show(a);
    sort(a.begin(), a.end());
    show(a);
    a.insert(a.begin() + 1, 7);
    a.erase(a.begin());
    a.pop_back();
    show(a);
    vector<int> b(3), c(2, 8), d = {1, 2, 3};
    show(b);
    show(c);
    show(d);
    b = d;
    printf("%d %d %d\n", b == d, b != c, c < d);
    b.resize(5);
    show(b);
    b.resize(1);
    show(b);
    b.clear();
    printf("%d %zu\n", (int)b.empty(), d.capacity());
    {
        vector<Item> v;
        v.push_back(Item(1));
        printf("| ");
        v.emplace_back(2);
        printf("| ");
        Item three(3);
        v.push_back(three);
        printf("| ");
        v.pop_back();
        printf("| ");
        vector<Item> w(std::move(v));
        printf("%zu %zu | ", v.size(), w.size());
    }
    printf("\n");
    vector<string> s;
    s.push_back("one");
    s.emplace_back("two");
    string t = "three";
    s.push_back(t);
    for (const auto &w : s)
        cout << w << " ";
    cout << s.front() << " " << s.back() << endl;
    vector<Point> pts;
    pts.push_back({1, 2});
    pts.push_back(Point{3, 4});
    for (auto &p : pts)
        p.x *= 10;
    for (const Point &p : pts)
        printf("%d:%d ", p.x, p.y);
    printf("\n");
    vector<vector<int>> grid(3, vector<int>(4, 0));
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++)
            grid[i][j] = i * j;
    for (const auto &row : grid)
        show(row);
    vector<pair<int, int>> ps;
    ps.emplace_back(4, 5);
    ps.push_back(make_pair(6, 7));
    for (auto &pr : ps)
        printf("%d-%d ", pr.first, pr.second);
    printf("\n");
    try {
        d.at(10) = 1;
    } catch (const out_of_range &e) {
        printf("%s\n", e.what());
    }
    int total = 0;
    for (vector<int>::iterator it = d.begin(); it != d.end(); ++it)
        total += *it;
    printf("%d\n", total);
    return 0;
}
