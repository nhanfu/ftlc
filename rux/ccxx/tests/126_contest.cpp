#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int INF = 1e9;
struct Edge { int to, w; };
vector<int> dijkstra(const vector<vector<Edge>> &g, int s) {
    vector<int> d(g.size(), INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    d[s] = 0;
    q.push({0, s});
    while (!q.empty()) {
        auto [du, u] = q.top();
        q.pop();
        if (du > d[u]) continue;
        for (auto [v, w] : g[u])
            if (du + w < d[v]) {
                d[v] = du + w;
                q.push({d[v], v});
            }
    }
    return d;
}
ll memo(int n) {
    static unordered_map<int, ll> m;
    if (n < 2) return n;
    if (m.count(n)) return m[n];
    return m[n] = (memo(n - 1) + memo(n - 2)) % 1000000007LL;
}
int main() {
    int n = 5;
    vector<vector<Edge>> g(n);
    auto add = [&](int a, int b, int w) { g[a].push_back({b, w}); g[b].push_back({a, w}); };
    add(0, 1, 4); add(0, 2, 1); add(2, 1, 2); add(1, 3, 1); add(2, 3, 5); add(3, 4, 3);
    for (int x : dijkstra(g, 0)) printf("%d ", x);
    printf("\n%lld %d\n", memo(80), __builtin_popcountll(123456789123LL));
    vector<vector<int>> grid = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            if (!i && !j) continue;
            int best = INF;
            if (i) best = min(best, grid[i - 1][j]);
            if (j) best = min(best, grid[i][j - 1]);
            grid[i][j] += best;
        }
    cout << grid[2][2] << " " << grid.size() << "x" << grid[0].size() << endl;
    string s = "abracadabra";
    map<char, int> freq;
    for (char c : s) freq[c]++;
    vector<pair<char, int>> v(freq.begin(), freq.end());
    sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return tie(b.second, a.first) < tie(a.second, b.first); });
    for (auto &[c, k] : v) cout << c << k << ' ';
    cout << "\n" << all_of(v.begin(), v.end(), [](auto &p) { return p.second > 0; }) << any_of(s.begin(), s.end(), [](char c) { return c == 'z'; }) << none_of(s.begin(), s.end(), ::isdigit) << "\n";
    int arr[] = {3, 1, 2};
    sort(begin(arr), end(arr));
    swap(arr[0], arr[2]);
    for (int x : arr) cout << x;
    cout << " " << *max_element(arr, arr + 3) << " " << INT_MAX << " " << LLONG_MIN << " " << fixed << setprecision(3) << sqrt(2.0) << " " << setw(8) << 3.5 << "|" << left << setw(6) << "ab" << "|\n";
}
