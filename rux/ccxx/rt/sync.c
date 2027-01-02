/* The runtime of <thread>, <atomic> and <mutex> in the Rux C++ path: pthreads and the compiler's atomics, which the
   C path has and the C++ front end does not. */
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int __cxxrt_thread_create(unsigned long *t, void *(*f)(void *), void *arg) { return pthread_create(t, 0, f, arg); }
int __cxxrt_thread_join(unsigned long t) { return pthread_join(t, 0); }
int __cxxrt_thread_detach(unsigned long t) { return pthread_detach(t); }
unsigned long __cxxrt_thread_self(void) { return pthread_self(); }
void __cxxrt_thread_yield(void) { sched_yield(); }
void __cxxrt_thread_sleep(long ns) {
  struct timespec ts;
  if (ns <= 0) return;
  ts.tv_sec = ns / 1000000000;
  ts.tv_nsec = ns % 1000000000;
  nanosleep(&ts, 0);
}
int __cxxrt_thread_count(void) { long n = sysconf(_SC_NPROCESSORS_ONLN); return n > 0 ? (int)n : 1; }

/* a std::mutex is the 40 bytes of a pthread_mutex_t; all zero is an unlocked one */
void __cxxrt_mutex_recursive(long *m) {
  pthread_mutexattr_t a;
  pthread_mutexattr_init(&a);
  pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
  pthread_mutex_init((pthread_mutex_t *)m, &a);
  pthread_mutexattr_destroy(&a);
}
void __cxxrt_mutex_lock(long *m) { pthread_mutex_lock((pthread_mutex_t *)m); }
int __cxxrt_mutex_trylock(long *m) { return pthread_mutex_trylock((pthread_mutex_t *)m) == 0; }
void __cxxrt_mutex_unlock(long *m) { pthread_mutex_unlock((pthread_mutex_t *)m); }

/* atomics of 1, 2, 4 and 8 bytes, every one sequentially consistent */
#define BY_SIZE(n, T, body) \
  switch (n) {              \
  case 1: { typedef unsigned char T; body; } break; \
  case 2: { typedef unsigned short T; body; } break; \
  case 4: { typedef unsigned int T; body; } break; \
  case 8: { typedef unsigned long T; body; } break; \
  default: abort();         \
  }

void __cxxrt_atomic_load(const void *p, void *out, int n) {
  BY_SIZE(n, U, *(U *)out = __atomic_load_n((const U *)p, __ATOMIC_SEQ_CST))
}
void __cxxrt_atomic_store(void *p, const void *v, int n) {
  BY_SIZE(n, U, __atomic_store_n((U *)p, *(const U *)v, __ATOMIC_SEQ_CST))
}
void __cxxrt_atomic_exchange(void *p, const void *v, void *out, int n) {
  BY_SIZE(n, U, *(U *)out = __atomic_exchange_n((U *)p, *(const U *)v, __ATOMIC_SEQ_CST))
}
int __cxxrt_atomic_cas(void *p, void *expected, const void *desired, int n) {
  int ok = 0;
  BY_SIZE(n, U, ok = __atomic_compare_exchange_n((U *)p, (U *)expected, *(const U *)desired, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST))
  return ok;
}
/* the read-modify-write ones give the old value */
long __cxxrt_atomic_add(void *p, long v, int n) {
  long old = 0;
  BY_SIZE(n, U, old = (long)__atomic_fetch_add((U *)p, (U)v, __ATOMIC_SEQ_CST))
  return old;
}
long __cxxrt_atomic_and(void *p, long v, int n) {
  long old = 0;
  BY_SIZE(n, U, old = (long)__atomic_fetch_and((U *)p, (U)v, __ATOMIC_SEQ_CST))
  return old;
}
long __cxxrt_atomic_or(void *p, long v, int n) {
  long old = 0;
  BY_SIZE(n, U, old = (long)__atomic_fetch_or((U *)p, (U)v, __ATOMIC_SEQ_CST))
  return old;
}
long __cxxrt_atomic_xor(void *p, long v, int n) {
  long old = 0;
  BY_SIZE(n, U, old = (long)__atomic_fetch_xor((U *)p, (U)v, __ATOMIC_SEQ_CST))
  return old;
}
void __cxxrt_atomic_fence(void) { __atomic_thread_fence(__ATOMIC_SEQ_CST); }

/* a std::condition_variable is the 48 bytes of a pthread_cond_t; all zero is a fresh one */
long __cxxrt_now_ns(void) {
  struct timespec ts;
  clock_gettime(CLOCK_REALTIME, &ts);
  return ts.tv_sec * 1000000000L + ts.tv_nsec;
}
void __cxxrt_cond_wait(long *c, long *m) { pthread_cond_wait((pthread_cond_t *)c, (pthread_mutex_t *)m); }
/* 1 when the time ran out */
int __cxxrt_cond_timedwait(long *c, long *m, long ns) {
  long at = __cxxrt_now_ns() + (ns > 0 ? ns : 0);
  struct timespec ts;
  ts.tv_sec = at / 1000000000L;
  ts.tv_nsec = at % 1000000000L;
  return pthread_cond_timedwait((pthread_cond_t *)c, (pthread_mutex_t *)m, &ts) == ETIMEDOUT;
}
void __cxxrt_cond_signal(long *c) { pthread_cond_signal((pthread_cond_t *)c); }
void __cxxrt_cond_broadcast(long *c) { pthread_cond_broadcast((pthread_cond_t *)c); }
