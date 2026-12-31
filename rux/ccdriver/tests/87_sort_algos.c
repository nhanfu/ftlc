#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int key;
  int id;
} Item;

static int cmp_key(const void *a, const void *b) {
  const Item *x = (const Item *)a;
  const Item *y = (const Item *)b;
  if (x->key != y->key) return x->key < y->key ? -1 : 1;
  return x->id < y->id ? -1 : x->id > y->id ? 1 : 0;
}

static void swap(Item *a, Item *b) {
  Item t = *a;
  *a = *b;
  *b = t;
}

static void sift(Item *a, int n, int i) {
  for (;;) {
    int l = 2 * i + 1, r = l + 1, m = i;
    if (l < n && cmp_key(&a[l], &a[m]) > 0) m = l;
    if (r < n && cmp_key(&a[r], &a[m]) > 0) m = r;
    if (m == i) return;
    swap(&a[i], &a[m]);
    i = m;
  }
}

static void heap_sort(Item *a, int n) {
  for (int i = n / 2 - 1; i >= 0; i--) sift(a, n, i);
  for (int i = n - 1; i > 0; i--) {
    swap(&a[0], &a[i]);
    sift(a, i, 0);
  }
}

static void merge(Item *a, Item *tmp, int lo, int mid, int hi) {
  int i = lo, j = mid, k = lo;
  while (i < mid && j < hi) {
    if (cmp_key(&a[i], &a[j]) <= 0) tmp[k++] = a[i++];
    else tmp[k++] = a[j++];
  }
  while (i < mid) tmp[k++] = a[i++];
  while (j < hi) tmp[k++] = a[j++];
  memcpy(a + lo, tmp + lo, (size_t)(hi - lo) * sizeof(Item));
}

static void merge_sort_rec(Item *a, Item *tmp, int lo, int hi) {
  if (hi - lo < 2) return;
  int mid = lo + (hi - lo) / 2;
  merge_sort_rec(a, tmp, lo, mid);
  merge_sort_rec(a, tmp, mid, hi);
  merge(a, tmp, lo, mid, hi);
}

static void quick_sort(Item *a, int lo, int hi) {
  if (lo >= hi) return;
  Item pivot = a[lo + (hi - lo) / 2];
  int i = lo, j = hi;
  while (i <= j) {
    while (cmp_key(&a[i], &pivot) < 0) i++;
    while (cmp_key(&a[j], &pivot) > 0) j--;
    if (i <= j) {
      swap(&a[i], &a[j]);
      i++;
      j--;
    }
  }
  if (lo < j) quick_sort(a, lo, j);
  if (i < hi) quick_sort(a, i, hi);
}

static void insertion_sort(Item *a, int n) {
  for (int i = 1; i < n; i++) {
    Item v = a[i];
    int j = i - 1;
    while (j >= 0 && cmp_key(&a[j], &v) > 0) {
      a[j + 1] = a[j];
      j--;
    }
    a[j + 1] = v;
  }
}

static unsigned checksum(const Item *a, int n) {
  unsigned h = 2166136261u;
  for (int i = 0; i < n; i++) {
    h = (h ^ (unsigned)a[i].key) * 16777619u;
    h = (h ^ (unsigned)a[i].id) * 16777619u;
  }
  return h;
}

static void fill(Item *a, int n, int seed) {
  unsigned x = (unsigned)seed;
  for (int i = 0; i < n; i++) {
    x = x * 1664525u + 1013904223u;
    a[i].key = (int)(x >> 8) % 1000;
    a[i].id = i;
  }
}

int main(void) {
  enum { N = 257 };
  Item base[N], a[N], tmp[N];
  fill(base, N, 12345);
  const char *names[] = {"heap", "merge", "quick", "insert"};
  for (int m = 0; m < 4; m++) {
    memcpy(a, base, sizeof a);
    if (m == 0) heap_sort(a, N);
    else if (m == 1) merge_sort_rec(a, tmp, 0, N);
    else if (m == 2) quick_sort(a, 0, N - 1);
    else insertion_sort(a, N);
    int sorted = 1;
    for (int i = 1; i < N; i++) if (cmp_key(&a[i - 1], &a[i]) > 0) sorted = 0;
    printf("%s %d %u\n", names[m], sorted, checksum(a, N));
  }
  memcpy(a, base, sizeof a);
  qsort(a, N, sizeof a[0], cmp_key);
  int key = 500;
  Item probe = {0, 0};
  int lo = 0, hi = N;
  while (lo < hi) {
    int mid = (lo + hi) / 2;
    if (a[mid].key < key) lo = mid + 1; else hi = mid;
  }
  probe = a[lo < N ? lo : N - 1];
  printf("qsort %u lower=%d %d\n", checksum(a, N), lo, probe.key);
  printf("bsearch=%d\n", bsearch(&probe, a, N, sizeof a[0], cmp_key) != NULL);
  return 0;
}
