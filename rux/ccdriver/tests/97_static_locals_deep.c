#include <stdio.h>
struct Node { int v; struct Node *next; };
static int *addr_local(int k) { static int a[5] = { 1, 2, 3, 4, 5 }; a[k % 5] += k; return a; }
static const char *name_of(int k) { static const char *tab[3] = { "zero", "one", "two" }; return tab[k % 3]; }
static struct Node *node_pool(int v) {
  static struct Node pool[4]; static int used;
  if (used >= 4) used = 0;
  struct Node *n = &pool[used++];
  n->v = v; n->next = 0; return n;
}
static struct Node *head_node(int v) { static struct Node head; head.v = v; head.next = 0; return &head; }
static int counter_a(void) { static int c; c += 3; return c; }
static int counter_b(void) { static int c = 10; c++; return c; }
static int fib_count(int n) { static int calls; calls++; return n < 2 ? n : fib_count(n-1) + fib_count(n-2); }
static int s_add(int a, int b) { return a + b; }
static int s_mul(int a, int b) { return a * b; }
static int fnptr_state(int x) {
  static int (*ops[3])(int, int);
  static int init;
  if (!init) { ops[0] = s_add; ops[1] = s_mul; ops[2] = s_add; init = 1; }
  return ops[x % 3](x, 2);
}
int main(void) {
  int s = 0;
  for (int i = 0; i < 4; i++) s += counter_a() * 10 + counter_b();
  for (int i = 0; i < 8; i++) s += fib_count(i);
  for (int i = 0; i < 5; i++) { int *p = addr_local(i); s += p[i % 5] + name_of(i)[0]; }
  struct Node *n = node_pool(7);
  struct Node *m = node_pool(8);
  struct Node *h = head_node(9);
  s += n->next ? 1 : 0;
  s += m->v + h->v + n->v;
  s += fnptr_state(1) + fnptr_state(2) + fnptr_state(4);
  printf("s=%d ca=%d cb=%d f=%d %s %s\n", s, counter_a(), counter_b(), fib_count(6), name_of(2), name_of(0));
  return s & 127;
}
