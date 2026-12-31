#include <stdio.h>
#include <pthread.h>
static int flag, data;
static void *w(void *a) { data = 42; __asm__ volatile("" ::: "memory"); flag = 1; __sync_synchronize(); return a; }
int main(void) {
  pthread_t t; pthread_create(&t, 0, w, 0);
  while (!flag) __asm__ __volatile__("" : : : "memory");
  printf("%d\n", data);
  asm volatile("" ::: "memory", "cc");
  for (int i = 0; i < 3; i++) { asm volatile("" :::); printf("%d ", i); }
  puts("");
  pthread_join(t, 0);
  return 0;
}
