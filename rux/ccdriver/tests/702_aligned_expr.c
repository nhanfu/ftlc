/* aligned() with a macro or an expression, and an attribute named by a macro, keep the layout gcc gives */
#include <stdio.h>
#include <stddef.h>
#define N 64
#define CA aligned(32)
#define PACKED __attribute__((__packed__))
struct __attribute__((aligned(N))) a { int x; };
struct __attribute__((aligned(1<<6))) b { int x; };
struct __attribute__((CA)) c { int x; };
struct PACKED d { char c; int x; };
struct e { char c; int x __attribute__((aligned(8*2))); char d; };
struct __attribute__((aligned(128 / (1 + 1)), packed)) f { char c; int x; };
int main(void) {
  printf("%zu %zu %zu %zu %zu %zu %zu %zu\n", sizeof(struct a), sizeof(struct b), sizeof(struct c), sizeof(struct d), sizeof(struct e), offsetof(struct e, x), sizeof(struct f), offsetof(struct f, x));
  return 0;
}
