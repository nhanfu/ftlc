/* The C++ runtime of the Rux C++ path: the helpers the front end calls (FTLC's runtime names), on top of libc. */
#include <stdio.h>
#include <stdlib.h>

void __ftl_osb_take(void) {}
void __ftl_put_i32(int v) { printf("%d", v); }
void __ftl_put_i64(long v) { printf("%ld", v); }
void __ftl_put_char(int c) { putchar(c); }
void __ftl_put_str(const char *s, long n) { fwrite(s, 1, (size_t)n, stdout); }
char *__ftl_alloc(long n) { return calloc(1, n > 0 ? (size_t)n : 1); }
char *__ftl_alloc_raw(long n) { return malloc(n > 0 ? (size_t)n : 1); }
