#include <stdlib.h>

int a(int x) {
  while (x) {
    break;
    x = 1;
  }
  for (;;) {
    continue;
    x++;
  }
}

int b(int x) {
  if (x) return 1;
  else return 2;
}

int c(int x) {
  if (x) return 1;
  exit(1);
}

int d(int x) {
  while (1) {
    if (x) break;
  }
}

int e(int x) {
  for (;;) { x++; }
}

int f(int x) {
  do { x--; } while (x > 0);
}

int g(int x) {
  switch (x) {
    case 1: return 1;
  }
}

int h(int x) {
  if (0) { return 1; }
}

int i(int x) {
  if (1) { return 1; }
}

int j(int x) {
again:
  if (x--) goto again;
}

int k(int x) {
  return x;
  return x + 1;
}

int l(int x) {
  return x;
  break_label:
  return 2;
}

int m(int x) {
  if (x) { return 1; x = 2; }
  return x;
  ;
}

_Noreturn void die(void);
int n(int x) {
  if (x) return x;
  die();
}
