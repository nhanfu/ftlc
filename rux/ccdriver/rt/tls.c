/* Thread-local objects for programs built by ftlc-rux.sh. The front end rewrites each use of a
   _Thread_local object x into *__rux_tls_addr(&x, sizeof x): x itself keeps the initial value and each
   thread works on its own copy, made at its first use. */
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

struct rux_tls_copy {
  void *image;
  void *data;
  struct rux_tls_copy *next;
};

static pthread_key_t rux_tls_key;
static pthread_once_t rux_tls_once = PTHREAD_ONCE_INIT;

static void rux_tls_release(void *p) {
  struct rux_tls_copy *c = p;
  while (c) {
    struct rux_tls_copy *next = c->next;
    free(c->data);
    free(c);
    c = next;
  }
}

static void rux_tls_start(void) {
  if (pthread_key_create(&rux_tls_key, rux_tls_release) != 0)
    abort();
}

void *__rux_tls_addr(void *image, unsigned long size) {
  struct rux_tls_copy *head, *c;
  pthread_once(&rux_tls_once, rux_tls_start);
  head = pthread_getspecific(rux_tls_key);
  for (c = head; c; c = c->next)
    if (c->image == image)
      return c->data;
  c = malloc(sizeof *c);
  if (!c)
    abort();
  c->data = malloc(size ? size : 1);
  if (!c->data)
    abort();
  memcpy(c->data, image, size);
  c->image = image;
  c->next = head;
  if (pthread_setspecific(rux_tls_key, c) != 0)
    abort();
  return c->data;
}
