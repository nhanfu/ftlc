// <pthread.h> for the Rux front end: a cleanup handler runs only at its pop
#ifndef FTL_RUX_PTHREAD_H
#define FTL_RUX_PTHREAD_H
#include <cstddef>
typedef unsigned long pthread_t;
struct pthread_attr_t {
    long __x[7];
};
struct pthread_mutex_t {
    long __x[5];
};
struct pthread_cond_t {
    long __x[6];
};
typedef int pthread_once_t;
typedef unsigned pthread_key_t;
#define PTHREAD_ONCE_INIT 0
#define PTHREAD_CREATE_JOINABLE 0
#define PTHREAD_CREATE_DETACHED 1
#define PTHREAD_MUTEX_INITIALIZER {{0}}
#define PTHREAD_COND_INITIALIZER {{0}}
#define pthread_cleanup_push(routine, arg) { void (*__cleanup)(void *) = (routine); void *__cleanup_arg = (arg);
#define pthread_cleanup_pop(execute) if (execute) __cleanup(__cleanup_arg); }
extern "C" {
int pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*f)(void *), void *arg);
int pthread_join(pthread_t t, void **result);
int pthread_detach(pthread_t t);
pthread_t pthread_self();
int pthread_equal(pthread_t a, pthread_t b);
void pthread_exit(void *result);
int pthread_attr_init(pthread_attr_t *a);
int pthread_attr_destroy(pthread_attr_t *a);
int pthread_attr_setstacksize(pthread_attr_t *a, size_t n);
int pthread_attr_setdetachstate(pthread_attr_t *a, int state);
int pthread_mutex_init(pthread_mutex_t *m, const void *a);
int pthread_mutex_destroy(pthread_mutex_t *m);
int pthread_mutex_lock(pthread_mutex_t *m);
int pthread_mutex_trylock(pthread_mutex_t *m);
int pthread_mutex_unlock(pthread_mutex_t *m);
int pthread_cond_init(pthread_cond_t *c, const void *a);
int pthread_cond_destroy(pthread_cond_t *c);
int pthread_cond_wait(pthread_cond_t *c, pthread_mutex_t *m);
int pthread_cond_signal(pthread_cond_t *c);
int pthread_cond_broadcast(pthread_cond_t *c);
int pthread_once(pthread_once_t *once, void (*f)());
int pthread_key_create(pthread_key_t *key, void (*drop)(void *));
int pthread_key_delete(pthread_key_t key);
int pthread_setspecific(pthread_key_t key, const void *value);
void *pthread_getspecific(pthread_key_t key);
}
#endif
