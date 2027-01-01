// Templates of one name, member templates of one name, empty packs, and containers built from ranges.
#include <algorithm>
#include <cstdio>
#include <deque>
#include <list>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

template <class U> struct Box { U v; };
template <class U> struct Bag { U v; };

template <class U> int kind(Box<U>) { return 1; }
template <class U> int kind(Bag<U>) { return 2; }
template <class T> int what(T) { return 1; }
template <class T> int what(T *) { return 2; }

struct Taker {
    int last;
    Taker() : last(0) {}
    template <class U> Taker(Box<U>) : last(10) {}
    template <class U> Taker(Bag<U>) : last(20) {}
    template <class U> void take(Box<U>) { last = 1; }
    template <class U> void take(Bag<U>) { last = 2; }
};

struct Zero {
    int x = 7;
};

template <class T, class... A> T *build(A &&...a) { return new T(std::forward<A>(a)...); }

int main() {
    Box<int> box{1};
    Bag<char> bag{'a'};
    int n = 0;
    printf("%d %d %d %d %d\n", kind(box), kind(bag), what(n), what(&n), what("s"));

    Taker t, from_box(box), from_bag(bag);
    t.take(bag);
    int first = t.last;
    t.take(box);
    printf("%d %d %d %d\n", first, t.last, from_box.last, from_bag.last);

    auto a = make_unique<Zero>();
    auto b = make_shared<int>();
    Zero *c = build<Zero>();
    printf("%d %d %d\n", a->x, *b, c->x);
    delete c;

    unordered_set<string> names;
    names.insert("bo");
    names.insert("ann");
    vector<string> who(names.begin(), names.end());
    sort(who.begin(), who.end());
    set<int> s = {3, 1, 2};
    list<int> l;
    l.push_back(7);
    deque<int> d;
    d.push_back(8);
    map<int, int> m;
    m[4] = 5;
    vector<int> vs(s.begin(), s.end()), vl(l.begin(), l.end()), vd(d.begin(), d.end()), vr(vs.rbegin(), vs.rend());
    vector<pair<int, int>> vm(m.begin(), m.end());
    vector<int> counted(3, 4);
    vector<double> reals(2, 5);
    printf("%s %s %d %d %d %d %d %d %g\n", who[0].c_str(), who[1].c_str(), vs[0], vl[0], vd[0], vr[0], vm[0].second,
           counted[2], reals[1]);
}
