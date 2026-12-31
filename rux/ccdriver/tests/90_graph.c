#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NV 12
#define INF 1000000000

typedef struct {
  int to;
  int w;
  int next;
} Edge;

static Edge edges[64];
static int head[NV];
static int ne;

static void add_edge(int a, int b, int w) {
  edges[ne].to = b;
  edges[ne].w = w;
  edges[ne].next = head[a];
  head[a] = ne++;
}

static int dijkstra(int src, int *dist, int *prev) {
  int used[NV];
  for (int i = 0; i < NV; i++) { dist[i] = INF; prev[i] = -1; used[i] = 0; }
  dist[src] = 0;
  for (int it = 0; it < NV; it++) {
    int u = -1;
    for (int i = 0; i < NV; i++) {
      if (!used[i] && dist[i] < INF && (u < 0 || dist[i] < dist[u])) u = i;
    }
    if (u < 0) break;
    used[u] = 1;
    for (int e = head[u]; e >= 0; e = edges[e].next) {
      int v = edges[e].to;
      int nd = dist[u] + edges[e].w;
      if (nd < dist[v]) {
        dist[v] = nd;
        prev[v] = u;
      }
    }
  }
  int far = 0;
  for (int i = 0; i < NV; i++) if (dist[i] < INF) far++;
  return far;
}

typedef struct {
  int v;
  int d;
} HeapItem;

static HeapItem heap[128];
static int hn;

static void hpush(int v, int d) {
  int i = hn++;
  heap[i].v = v;
  heap[i].d = d;
  while (i > 0) {
    int p = (i - 1) / 2;
    if (heap[p].d <= heap[i].d) break;
    HeapItem t = heap[p];
    heap[p] = heap[i];
    heap[i] = t;
    i = p;
  }
}

static HeapItem hpop(void) {
  HeapItem top = heap[0];
  heap[0] = heap[--hn];
  int i = 0;
  for (;;) {
    int l = 2 * i + 1, r = l + 1, m = i;
    if (l < hn && heap[l].d < heap[m].d) m = l;
    if (r < hn && heap[r].d < heap[m].d) m = r;
    if (m == i) break;
    HeapItem t = heap[m];
    heap[m] = heap[i];
    heap[i] = t;
    i = m;
  }
  return top;
}

static int dijkstra_heap(int src, int *dist) {
  for (int i = 0; i < NV; i++) dist[i] = INF;
  hn = 0;
  dist[src] = 0;
  hpush(src, 0);
  while (hn > 0) {
    HeapItem it = hpop();
    if (it.d != dist[it.v]) continue;
    for (int e = head[it.v]; e >= 0; e = edges[e].next) {
      int v = edges[e].to;
      int nd = it.d + edges[e].w;
      if (nd < dist[v]) {
        dist[v] = nd;
        hpush(v, nd);
      }
    }
  }
  int sum = 0;
  for (int i = 0; i < NV; i++) if (dist[i] < INF) sum += dist[i];
  return sum;
}

int main(void) {
  for (int i = 0; i < NV; i++) head[i] = -1;
  static const int E[][3] = {
    {0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 5}, {2, 3, 8}, {3, 4, 3},
    {2, 4, 6}, {4, 5, 2}, {5, 6, 7}, {4, 6, 1}, {6, 7, 4}, {3, 7, 9},
    {7, 8, 2}, {8, 9, 5}, {6, 9, 3}, {9, 10, 1}, {10, 11, 6}, {8, 11, 7},
    {5, 9, 4}, {1, 5, 11}
  };
  for (int i = 0; i < 20; i++) add_edge(E[i][0], E[i][1], E[i][2]);
  int dist[NV], prev[NV], dist2[NV];
  int reach = dijkstra(0, dist, prev);
  int hsum = dijkstra_heap(0, dist2);
  printf("reach=%d hsum=%d\n", reach, hsum);
  for (int i = 0; i < NV; i++) {
    int path[NV], pn = 0;
    for (int v = i; v != -1; v = prev[v]) path[pn++] = v;
    printf("%d:%d/%d/%d", i, dist[i], dist2[i], dist[i] == dist2[i]);
    putchar(' ');
    for (int k = pn - 1; k >= 0; k--) printf("%d%s", path[k], k ? "-" : "");
    putchar('\n');
  }
  return 0;
}
