/* Thread-local objects for programs built by ftlc-rux.sh. The front end rewrites each use of a
   _Thread_local object x into *__rux_tls_addr(&x, sizeof x): x itself keeps the initial value and each
   thread works on its own copy, made at its first use. */
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

struct rux_tls_copy {
  void *image;
  void *data;
  void (*kill)(void *); /* the destructor of a C++ thread_local object, or 0 */
  unsigned long size, one;
  struct rux_tls_copy *next;
};

static pthread_key_t rux_tls_key;
static pthread_once_t rux_tls_once = PTHREAD_ONCE_INIT;

static void rux_tls_release(void *p) {
  struct rux_tls_copy *c = p;
  while (c) {
    struct rux_tls_copy *next = c->next;
    if (c->kill)
      for (unsigned long at = c->size; at >= c->one; at -= c->one)
        c->kill((char *)c->data + at - c->one);
    free(c->data);
    free(c);
    c = next;
  }
}

/* the main thread ends in exit(), which runs no key destructors */
static void rux_tls_exit(void) {
  struct rux_tls_copy *c = pthread_getspecific(rux_tls_key);
  pthread_setspecific(rux_tls_key, 0);
  rux_tls_release(c);
}

static void rux_tls_register(void) {
  if (atexit(rux_tls_exit) != 0)
    abort();
}

static void rux_tls_start(void) {
  if (pthread_key_create(&rux_tls_key, rux_tls_release) != 0)
    abort();
}

static struct rux_tls_copy *rux_tls_copy_of(void *image, unsigned long size) {
  struct rux_tls_copy *head, *c;
  pthread_once(&rux_tls_once, rux_tls_start);
  head = pthread_getspecific(rux_tls_key);
  for (c = head; c; c = c->next)
    if (c->image == image)
      return c;
  c = malloc(sizeof *c);
  if (!c)
    abort();
  c->data = malloc(size ? size : 1);
  if (!c->data)
    abort();
  memcpy(c->data, image, size);
  c->image = image;
  c->kill = 0;
  c->next = head;
  if (pthread_setspecific(rux_tls_key, c) != 0)
    abort();
  return c;
}

void *__rux_tls_addr(void *image, unsigned long size) {
  return rux_tls_copy_of(image, size)->data;
}

void *__rux_tls_addr_d(void *image, unsigned long size, void (*kill)(void *), unsigned long one) {
  static pthread_once_t at_exit = PTHREAD_ONCE_INIT;
  struct rux_tls_copy *c = rux_tls_copy_of(image, size);
  if (!c->kill) {
    c->kill = kill;
    c->size = size;
    c->one = one;
    pthread_once(&at_exit, rux_tls_register);
  }
  return c->data;
}
