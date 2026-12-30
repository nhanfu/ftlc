#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { char *data; size_t len, cap; } buf_t;
static void put(buf_t *b, const char *s) {
    size_t n = strlen(s);
    if (b->len + n + 1 > b->cap) {
        b->cap = (b->len + n + 1) * 2;
        b->data = realloc(b->data, b->cap);
    }
    memcpy(b->data + b->len, s, n + 1);
    b->len += n;
}
int main(void) {
    buf_t b = {0};
    for (int i = 0; i < 50; i++) put(&b, "ab");
    printf("len=%zu cap>=len:%d\n", b.len, b.cap >= b.len + 1);
    printf("%.10s\n", b.data);
    free(b.data);
    int *z = calloc(100, sizeof *z);
    long s = 0;
    for (int i = 0; i < 100; i++) s += z[i];
    printf("zero sum=%ld\n", s);
    free(z);
    return 0;
}
