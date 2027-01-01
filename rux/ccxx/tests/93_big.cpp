#include <algorithm>
#include <cstdio>
#include <deque>
#include <functional>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;
struct Account { string owner; double balance; vector<string> log; };
class Bank {
    map<int, Account> accounts;
    unordered_map<string, int> by_owner;
    set<int> frozen;
    deque<pair<int, double>> pending;
    list<string> audit;
    stack<int> undo;
    queue<string> mail;
    priority_queue<pair<double, int>> rich;
    unordered_set<string> names;
    int next = 100;
public:
    int open(const string &who, double amount) {
        int id = next++;
        accounts[id] = Account{who, amount, {}};
        by_owner[who] = id;
        names.insert(who);
        audit.push_back("open " + who);
        undo.push(id);
        return id;
    }
    void transfer(int from, int to, double x) {
        if (frozen.count(from)) { mail.push("frozen " + to_string(from)); return; }
        pending.push_back({from, -x});
        pending.push_back({to, x});
    }
    void settle() {
        while (!pending.empty()) {
            auto [id, x] = pending.front();
            pending.pop_front();
            accounts[id].balance += x;
            accounts[id].log.push_back(to_string((int)x));
        }
    }
    void report() {
        for (auto &[id, a] : accounts)
            rich.push({a.balance, id});
        while (!rich.empty()) {
            auto [bal, id] = rich.top();
            rich.pop();
            cout << id << " " << accounts[id].owner << " " << bal << " [";
            for (const auto &e : accounts[id].log)
                cout << e << ";";
            cout << "]\n";
        }
        vector<string> who(names.begin(), names.end());
        sort(who.begin(), who.end());
        ostringstream os;
        for (const auto &w : who)
            os << w << ",";
        cout << os.str() << endl;
        for (const auto &a : audit)
            cout << a << "|";
        cout << endl;
        while (!mail.empty()) { cout << mail.front() << endl; mail.pop(); }
        cout << undo.top() << " " << by_owner["bo"] << endl;
    }
    void freeze(int id) { frozen.insert(id); }
};
int main() {
    auto bank = make_unique<Bank>();
    int a = bank->open("ann", 100), b = bank->open("bo", 50), c = bank->open("cy", 75);
    bank->transfer(a, b, 30);
    bank->freeze(c);
    bank->transfer(c, a, 10);
    bank->settle();
    bank->report();
    function<int(int)> sq = [](int x) { return x * x; };
    vector<int> v(10);
    iota(v.begin(), v.end(), 1);
    transform(v.begin(), v.end(), v.begin(), sq);
    printf("%d %d\n", accumulate(v.begin(), v.end(), 0), *max_element(v.begin(), v.end()));
    auto t = make_tuple(1, string("x"), 2.5);
    printf("%d %s %g\n", get<0>(t), get<1>(t).c_str(), get<2>(t));
    shared_ptr<string> p = make_shared<string>("hi");
    auto q = p;
    printf("%ld %s\n", p.use_count(), q->c_str());
}
