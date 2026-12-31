#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int depth;

static void note(int *p) { printf("leave %d\n", *p); }
static void freep(void *p) { free(*(void **)p); depth--; printf("freed, depth %d\n", depth); }
static int drop(int *p) { *p = -1; return 0; }

#define AUTO_FREE __attribute__((cleanup(freep)))
#define NOTE __attribute__((__cleanup__(note)))

static int simple(void) {
    int a NOTE = 1;
    int b NOTE = 2;
    return a + b;
}

static int early(int n) {
    NOTE int a = 10;
    if (n > 0) {
        int __attribute__((cleanup(note))) b = 11;
        return a + b;
    }
    a = 12;
    return a;
}

static int ret_value_first(void) {
    int x __attribute__((cleanup(drop))) = 5;
    return x * 2;
}

static void loops(void) {
    for (int i = 0; i < 5; i++) {
        int v NOTE = i * 100;
        if (i == 1) continue;
        if (i == 3) break;
        printf("body %d\n", v);
    }
    int k = 0;
    while (k < 2) {
        NOTE int w = 200 + k;
        k++;
    }
    do {
        int z NOTE = 300;
    } while (0);
    for (int q NOTE = 400; q < 402; q++) {
        printf("q %d\n", q);
    }
}

static void switches(int s) {
    switch (s) {
    case 1: {
        int v NOTE = 501;
        break;
    }
    case 2:
        for (;;) {
            int u NOTE = 502;
            break;
        }
        break;
    default:
        printf("none\n");
    }
}

static int gotos(int n) {
    int outer NOTE = 600;
    {
        int inner NOTE = 601;
        if (n) goto out;
        printf("fell %d\n", inner);
    }
    printf("after\n");
out:
    return outer;
}

static int again(void) {
    int count = 0;
retry:;
    {
        int t NOTE = 700 + count;
        if (++count < 3) goto retry;
    }
    return count;
}

static void strings(void) {
    char *AUTO_FREE s = strdup("hello");
    AUTO_FREE char *t = strdup("world");
    depth += 2;
    printf("%s %s\n", s, t);
}

struct pair { int a, b; };

static struct pair make(void) {
    int n NOTE = 800;
    struct pair p = {n, n + 1};
    return p;
}

int main(void) {
    printf("%d\n", simple());
    printf("%d\n", early(1));
    printf("%d\n", early(0));
    printf("%d\n", ret_value_first());
    loops();
    switches(1);
    switches(2);
    switches(3);
    printf("%d\n", gotos(1));
    printf("%d\n", gotos(0));
    printf("%d\n", again());
    strings();
    struct pair p = make();
    printf("%d %d\n", p.a, p.b);
    int last NOTE = 900;
    return 0;
}
