#include <stdio.h>
#include <pthread.h>
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static long total;
static void *work(void *arg) {
  int id = *(int *)arg;
  for (int i = 0; i < 100000; i++) { pthread_mutex_lock(&m); total += id; pthread_mutex_unlock(&m); }
  return arg;
}
int main(void) {
  pthread_t th[4]; int ids[4];
  for (int i = 0; i < 4; i++) { ids[i] = i + 1; if (pthread_create(&th[i], 0, work, &ids[i])) return 2; }
  for (int i = 0; i < 4; i++) { void *r; pthread_join(th[i], &r); printf("%d ", *(int *)r); }
  printf("total %ld %d\n", total, (int)sizeof(pthread_mutex_t));
  return 0;
}
