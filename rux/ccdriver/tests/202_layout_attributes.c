#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/epoll.h>
struct __attribute__((packed)) S { char a; int b; short c; };
struct T { char a; int b __attribute__((aligned(16))); char c; };
typedef struct { char tag; long v; } __attribute__((__packed__)) U;
struct V { char a; } __attribute__((aligned(32)));
struct W { char x; __attribute__((aligned(8))) char y; };
struct __attribute__((packed, aligned(4))) X { char a; int b; };
union __attribute__((packed)) Y { int i; char c[5]; };
struct Z { char k; struct S s; int tail; };
static struct S gs = { 1, 2, 3 };
static struct S bump(struct S s) { s.b += 10; s.c++; return s; }
int main(void) {
  struct S s = {5, 600, 7}, arr[3] = {{1,2,3},{4,5,6},{7,8,9}};
  struct S t = bump(s), *p = &arr[1];
  p->b += 100;
  U u = {1, 1234567890123L};
  struct Z z = {1, {2, 3, 4}, 5};
  struct epoll_event ev = { EPOLLIN, { .u64 = 0x1122334455667788ull } };
  printf("%zu %zu %zu %zu %zu %zu %zu %zu %zu\n", sizeof(struct S), sizeof(struct T), sizeof(U), sizeof(struct V), sizeof(struct W), sizeof(struct X), sizeof(union Y), sizeof(struct Z), sizeof ev);
  printf("%zu %zu %zu %zu %zu %zu\n", offsetof(struct S, b), offsetof(struct S, c), offsetof(struct T, b), offsetof(struct T, c), offsetof(struct W, y), offsetof(struct Z, tail));
  printf("%d %d %d %d %d %d %ld %d %d\n", gs.b, t.a, t.b, t.c, p->b, arr[2].c, u.v, z.s.b, z.tail);
  printf("%llx %u\n", (unsigned long long)ev.data.u64, (unsigned)ev.events);
  unsigned char raw[sizeof s]; memcpy(raw, &s, sizeof s);
  for (size_t i = 0; i < sizeof s; i++) printf("%02x", raw[i]);
  puts("");
  return 0;
}
