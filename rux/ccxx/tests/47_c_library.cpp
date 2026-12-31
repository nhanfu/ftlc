#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <cassert>
#include <climits>
#include <cmath>
#include <cctype>
using namespace std;
const int MAXN = 100;
int memo[MAXN];
int ways(int n) { if (n <= 1) return 1; int &r = memo[n]; if (r) return r; return r = (ways(n - 1) + ways(n - 2)) % 10007; }
struct Edge { int to, w; };
struct Graph {
  static const int V = 6;
  Edge adj[V][V]; int deg[V] = {};
  void add(int a, int b, int w) { adj[a][deg[a]++] = {b, w}; adj[b][deg[b]++] = {a, w}; }
  int shortest(int s, int t) const {
    int dist[V]; bool seen[V] = {false};
    for (int i = 0; i < V; ++i) dist[i] = INT_MAX;
    dist[s] = 0;
    for (;;) {
      int u = -1;
      for (int i = 0; i < V; ++i) if (!seen[i] && dist[i] != INT_MAX && (u < 0 || dist[i] < dist[u])) u = i;
      if (u < 0) break;
      seen[u] = true;
      for (int k = 0; k < deg[u]; ++k) { const Edge &e = adj[u][k]; if (dist[u] + e.w < dist[e.to]) dist[e.to] = dist[u] + e.w; }
    }
    return dist[t];
  }
};
union FloatBits { float f; uint32_t u; };
int main() {
  Graph g; g.add(0, 1, 7); g.add(0, 2, 9); g.add(0, 5, 14); g.add(1, 2, 10); g.add(1, 3, 15); g.add(2, 3, 11); g.add(2, 5, 2); g.add(3, 4, 6);
  printf("%d %d\n", g.shortest(0, 4), ways(30));
  FloatBits b; b.f = 1.5f; printf("%08x\n", b.u);
  assert(g.deg[0] == 3);
  char line[] = "one two three"; int words = 0; for (char *t = strtok(line, " "); t; t = strtok(nullptr, " ")) words++;
  printf("%d %d %.3f %d\n", words, abs(-7), fabs(-2.5), atoi("123") + 1);
  int *h = (int *)calloc(10, sizeof(int)); for (int i = 0; i < 10; i++) h[i] = i * i; printf("%d\n", h[9]); free(h);
  long long acc = 1; for (int i = 1; i <= 15; i++) acc *= i; printf("%lld %llu\n", acc, ULLONG_MAX);
  printf("%.2f %.2f %d\n", sin(1.0), exp(1.0), isdigit('5') != 0);
  return 0;
}
