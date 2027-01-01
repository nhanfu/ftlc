/* The C++ runtime of the Rux C++ path: the helpers the front end calls (FTLC's runtime names with __cxxrt_ for __ftl_, which mangle.awk renames), on top of libc. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void __cxxrt_osb_take(void) {}
void __cxxrt_put_i32(int v) { printf("%d", v); }
void __cxxrt_put_i64(long v) { printf("%ld", v); }
void __cxxrt_put_char(int c) { putchar(c); }
/* a length of 0 with a %s argument means "up to the NUL", as in FTLC */
void __cxxrt_put_str(const char *s, long n) { fwrite(s, 1, n ? (size_t)n : strlen(s), stdout); }
char *__cxxrt_alloc(long n) { return calloc(1, n > 0 ? (size_t)n : 1); }
char *__cxxrt_alloc_raw(long n) { return malloc(n > 0 ? (size_t)n : 1); }

/* objects with static storage duration that have destructors: the front end's main.statics runs them */
void (*__cxxrt_statics_fn)(void);
void __cxxrt_run_statics(void) { __cxxrt_statics_fn(); }
void __cxxrt_statics_register(long *seq, void (*fn)(void)) {
  (void)seq;
  if (!__cxxrt_statics_fn) { __cxxrt_statics_fn = fn; atexit(__cxxrt_run_statics); }
}
int __cxxrt_run_atexit_after(long k) { (void)k; return 0; }
int __cxxrt_is_constant_evaluated(void) { return 0; }

/* exceptions: the thrown object, and the end of a program that did not catch one */
void __cxxrt_terminate(void) { fflush(stdout); abort(); }
void *__cxxrt_exc_alloc(long n) { void *p = calloc(1, n > 0 ? (size_t)n : 1); if (!p) abort(); return p; }

/* stdin, stdout and stderr, which the front end names through this */
void *__cxxrt_std_stream(int k) { return k == 0 ? (void *)stdin : k == 1 ? (void *)stdout : (void *)stderr; }
