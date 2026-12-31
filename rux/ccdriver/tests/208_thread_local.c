#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <threads.h>
_Thread_local int t = 5;
__thread long arr[4] = {1, 2, 3, 4};
static thread_local struct { int a; char s[8]; } rec = {7, "ab"};
static __thread char *ptr;
extern __thread int t;
static int counter(void) { static __thread int n; return ++n; }
static void *w(void *a) {
  t += 10; arr[1] += (long)a; rec.a++; strcat(rec.s, "x"); counter(); counter();
  ptr = rec.s; int *pt = &t; *pt += 100;
  printf("th %ld: %d %ld %d %s %d %s %zu %zu\n", (long)a, t, arr[1], rec.a, rec.s, counter(), ptr, sizeof arr, sizeof t);
  return (void *)(long)t;
}
int main(void) {
  pthread_t th; void *r;
  for (long i = 1; i <= 2; i++) { pthread_create(&th, 0, w, (void *)i); pthread_join(th, &r); printf("%ld %d\n", (long)r, t); }
  t++; arr[3]--; t += 2;
  printf("%d %ld %ld %d %s %d\n", t, arr[1], arr[3], rec.a, rec.s, counter());
  return 0;
}
