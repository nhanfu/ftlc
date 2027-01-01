#include <bits/stdc++.h>
using namespace std;
struct Edge { int to, w; };
int main() {
    vector<vector<Edge>> g(5);
    g[0].push_back({1, 4}); g[0].push_back({2, 1}); g[2].push_back({1, 2}); g[1].push_back({3, 1}); g[2].push_back({3, 5});
    vector<long long> dist(5, LLONG_MAX);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    dist[0] = 0; pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (const auto &[v, w] : g[u]) if (d + w < dist[v]) { dist[v] = d + w; pq.emplace(dist[v], v); }
    }
    for (auto d : dist) cout << (d == LLONG_MAX ? -1 : d) << ' ';
    cout << '\n';
    auto cmp = [](const pair<int,string> &a, const pair<int,string> &b) { return a.first > b.first; };
    priority_queue<pair<int,string>, vector<pair<int,string>>, decltype(cmp)> q2(cmp);
    q2.push({3,"c"}); q2.push({1,"a"}); q2.push({2,"b"});
    while (q2.size()) { cout << q2.top().second; q2.pop(); }
    cout << endl;
    set<int, greater<int>> s = {3, 1, 4, 1, 5};
    for (int x : s) cout << x;
    cout << endl;
    vector<int> v(10); iota(v.begin(), v.end(), 1);
    reverse(v.begin(), v.end());
    auto it = find_if(v.begin(), v.end(), [](int x){ return x < 5; });
    cout << *it << " " << accumulate(v.begin(), v.end(), 0) << " " << count_if(v.begin(), v.end(), [](int x){return x%2;}) << " " << max({1,9,3}) << " " << *max_element(v.begin(), v.end()) << endl;
    sort(v.begin(), v.end());
    cout << (lower_bound(v.begin(), v.end(), 5) - v.begin()) << " " << binary_search(v.begin(), v.end(), 11) << endl;
    string text = "the quick brown fox jumps over the lazy dog the end";
    map<string,int> freq; stringstream ss(text); string w; while (ss >> w) freq[w]++;
    vector<pair<string,int>> items(freq.begin(), freq.end());
    stable_sort(items.begin(), items.end(), [](auto &a, auto &b){ return a.second > b.second; });
    for (int i = 0; i < 3; i++) cout << items[i].first << ":" << items[i].second << " ";
    cout << endl;
    string p = "abc"; do { cout << p << ' '; } while (next_permutation(p.begin(), p.end()));
    cout << endl;
    cout << (char)toupper('a') << (isdigit('5') != 0) << " " << fixed << setprecision(3) << sqrt(2.0) << " " << pow(2, 10) << " " << abs(-5) << endl;
}
