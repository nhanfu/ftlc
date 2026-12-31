#include <stdio.h>
#include <setjmp.h>

static jmp_buf jb1, jb2;
static int trace[16];
static int ti;

static void record(int x) {
  if (ti < 16) trace[ti++] = x;
}

static void jump_deep(int n, int code) {
  record(n);
  if (n > 0) {
    jump_deep(n - 1, code);
  } else {
    longjmp(jb1, code);
  }
}

static int probe(int n, jmp_buf *env) {
  volatile int acc = 0;
  for (int i = 0; i < n; i++) {
    acc += i;
    if (i == 3) longjmp(*env, i + 100);
  }
  return acc;
}

int main(void) {
  int r = setjmp(jb1);
  if (r == 0) {
    record(1);
    jump_deep(4, 37);
    record(2);
  } else {
    record(r);
    printf("first %d\n", r);
  }
  for (int k = 0; k < 3; k++) {
    int v = setjmp(jb2);
    if (v == 0) {
      record(100 + k);
      longjmp(jb2, k + 5);
    } else {
      printf("loop %d %d\n", k, v);
    }
  }
  r = setjmp(jb1);
  if (r == 0) {
    int q = probe(10, &jb1);
    printf("unreached %d\n", q);
  } else {
    printf("probe %d\n", r);
  }
  printf("trace");
  for (int i = 0; i < ti; i++) printf(" %d", trace[i]);
  printf("\n");
  switch (r) {
    case 1: printf("bad\n"); break;
    case 103: printf("case %d\n", r); break;
    default: printf("other %d\n", r); break;
  }
  return 0;
}
