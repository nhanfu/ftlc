#include <stdlib.h>
typedef struct node { struct node *next; int val; unsigned flags; } node_t;
typedef unsigned long ul;
enum color { RED, GREEN = 5, BLUE };
static const int LIMIT = 10;

static inline int sum(node_t *n) {
  int s = 0;
  for (node_t *p = n; p; p = p->next) s += p->val;
  return s;
}

int f(node_t *n, ul big, int i, enum color c) {
  int k = LIMIT;
  if (n->flags >= 0) k++;
  if (n->flags < 0U) k++;
  if (i == big) k++;
  if (i < big
      && i > 0) k++;
  if (c == RED || c == RED) k++;
  if (i < sizeof(node_t)) k++;
  if ((unsigned)i >= 0) k++;
  if (i < 0x80000000) k++;
  if (n->val < n->flags) k++;
  if (n->val ==
      n->val) k++;
  do k--; while (i = k);
  do { k--; } while ((i = k));
  if (k)
    ;
  else
    ;
  if (k) k = 1;
  else if (i) k = 2;
  else if (k) k = 3;
  return k ? LIMIT : LIMIT;
}
