#include <stdio.h>
#include "local_header.h"
int total;
long area(const point *p, int scale) { return p->y * p->x; }
size_t count(struct list *head) { size_t n = 0; for (; head; head = head->next) n++; return n; }
int main(void) {
  point p = { 1, 2 };
  enum color c = RED;
  struct list l = { 0 };
  unsigned u = 1;
  int unused;
  switch (c) { case RED: break; }
  printf("%d %d %s\n", area(&p, 1), count(&l), p.x);
  if (total < u) return LIMIT;
  p.name[LIMIT] = 0;
  return 0;
}
