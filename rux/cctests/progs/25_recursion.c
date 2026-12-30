#include <stdio.h>
static long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
static int ack(int m, int n) {
    if (m == 0) return n + 1;
    if (n == 0) return ack(m - 1, 1);
    return ack(m - 1, ack(m, n - 1));
}
static int hanoi(int n, char from, char to, char via, int *moves) {
    if (n == 0) return 0;
    hanoi(n - 1, from, via, to, moves);
    (*moves)++;
    return hanoi(n - 1, via, to, from, moves) + 1;
}
int main(void) {
    printf("fib(20)=%ld\n", fib(20));
    printf("ack(2,3)=%d\n", ack(2, 3));
    int moves = 0;
    hanoi(6, 'A', 'C', 'B', &moves);
    printf("moves=%d\n", moves);
    return 0;
}
