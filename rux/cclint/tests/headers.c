#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <pthread.h>
#include <time.h>
#include <inttypes.h>
#include <fcntl.h>
#include <limits.h>
#include <string.h>
static jmp_buf env;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
static void *work(void *arg) { pthread_mutex_lock(&lock); return NULL; }
int main(void) {
  pthread_t th;
  pthread_create(&th, NULL, work, NULL);
  pthread_join(th, NULL);
  if (setjmp(env)) longjmp(env, 1);
  div_t d = div(7, 2);
  ldiv_t l = ldiv(7L, 2L);
  lldiv_t q = lldiv(7, 2);
  printf("%s %s %s %s\n", d.quot, l.rem, q.quot, th);
  time_t now = time(NULL);
  struct tm t;
  t.tm_year = 125; t.tm_mon = 1;
  struct tm *p = localtime(&now);
  printf("%s %s %s\n", t.tm_year, p->tm_hour, now);
  int64_t big = 5; uint32_t u = 1; size_t z = 2;
  printf("%" PRId64 " %" PRIu32 " %5" PRIx64 "|\n", big, u, (uint64_t)big);
  printf("%" PRId64 "\n", u);
  printf("%s %" PRIu64 "\n", "x", z);
  int flags = O_CREAT | O_WRONLY | O_TRUNC;
  printf("%s %s\n", flags, INT_MAX);
  printf("%s\n", WCHAR_MAX);
  int unused_after = 1;
  clock_t c = clock();
  printf("%s %s\n", c, CLOCKS_PER_SEC);
  return 0;
}
