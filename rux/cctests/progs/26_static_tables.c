#include <stdio.h>
static int counter(void) {
    static int n = 100;
    return ++n;
}
static const char *words[] = {"zero", "one", "two", "three"};
static int primes[] = {2, 3, 5, 7, 11, 13};
int global_total = 5;
static struct { const char *name; int size; } items[] = {{"a", 1}, {"bb", 22}, {"ccc", 333}};
int main(void) {
    counter();
    printf("%d %d\n", counter(), global_total);
    for (int i = 0; i < 4; i++) printf("%s ", words[i]);
    putchar('\n');
    int s = 0;
    for (unsigned i = 0; i < sizeof primes / sizeof primes[0]; i++) s += primes[i];
    printf("sum=%d\n", s);
    for (unsigned i = 0; i < sizeof items / sizeof items[0]; i++)
        printf("%s:%d ", items[i].name, items[i].size);
    putchar('\n');
    global_total += 10;
    printf("%d\n", global_total);
    return 0;
}
