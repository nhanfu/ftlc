#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>
#include <stdlib.h>
static atomic_int c; static long big; static atomic_flag lk = ATOMIC_FLAG_INIT; static int guarded;
static _Atomic double dd;
static void *work(void *a) {
  for (int i = 0; i < 100000; i++) {
    atomic_fetch_add(&c, 1);
    __sync_add_and_fetch(&big, 3);
    while (atomic_flag_test_and_set(&lk)) ;
    guarded++;
    atomic_flag_clear(&lk);
  }
  return a;
}
int main(void) {
  pthread_t t[4];
  for (int i = 0; i < 4; i++) pthread_create(&t[i], 0, work, 0);
  for (int i = 0; i < 4; i++) pthread_join(t[i], 0);
  printf("%d %ld %d\n", atomic_load(&c), big, guarded);
  int x = 10, e = 10;
  printf("%d %d %d\n", __sync_fetch_and_or(&x, 5), __atomic_xor_fetch(&x, 6, __ATOMIC_SEQ_CST), x);
  printf("%d %d ", atomic_compare_exchange_strong(&c, &e, 1), e);
  printf("%d %d\n", atomic_compare_exchange_strong(&c, &e, 1), atomic_load(&c));
  atomic_store(&dd, 2.5); printf("%g %g\n", atomic_load(&dd), atomic_exchange(&dd, 7.5));
  signed char sc = -3; short sh = 100; int *p = &x, *q = &e;
  printf("%d %d %d %d\n", __atomic_fetch_add(&sc, -2, 5), sc, __sync_val_compare_and_swap(&sh, 100, -7), sh);
  printf("%d\n", __atomic_exchange_n(&p, q, 5) == &x && p == q);
  printf("%d %d\n", __sync_bool_compare_and_swap(&x, 999, 1), __sync_nand_and_fetch(&x, 3));
  __sync_synchronize(); atomic_thread_fence(memory_order_seq_cst);
  return 0;
}
