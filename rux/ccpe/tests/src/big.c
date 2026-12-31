#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static double table[4096];
static const char *names[] = {"alpha", "beta", "gamma", "delta", "epsilon", "zeta", "eta", "theta"};
int big_array[20000];
__thread int tls_counter = 3;
__thread long tls_big[64] = {1, 2, 3};
struct node { int v; struct node *next; } nodes[300];
static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
#define F(n) int f##n(int x) { int s = 0; for (int i = 0; i < x + n; i++) s += i * n ^ (x >> (n % 5)); return s + big_array[n % 19999]; }
F(1) F(2) F(3) F(4) F(5) F(6) F(7) F(8) F(9) F(10) F(11) F(12) F(13) F(14) F(15) F(16)
F(17) F(18) F(19) F(20) F(21) F(22) F(23) F(24) F(25) F(26) F(27) F(28) F(29) F(30) F(31) F(32)
int main(int argc, char **argv) {
    for (int i = 0; i < 4096; i++) table[i] = sqrt((double)i) * 1.5;
    for (int i = 0; i < 20000; i++) big_array[i] = (i * 2654435761u) >> 7;
    qsort(big_array, 20000, sizeof(int), cmp);
    for (int i = 0; i < 299; i++) { nodes[i].v = i; nodes[i].next = &nodes[i + 1]; }
    char *p = malloc(100);
    snprintf(p, 100, "%s %d %f", names[argc % 8], f5(argc), table[argc]);
    printf("%s %d %ld\n", p, tls_counter, tls_big[argc % 64]);
    free(p);
    return (int)(f1(argc) + f32(argc) + nodes[7].v + strlen(names[3]) + (int)fabs(-2.5)) & 63;
}
