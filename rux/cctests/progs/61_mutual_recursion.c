#include <stdio.h>
static int is_odd(unsigned n);
static int is_even(unsigned n) { return n == 0 ? 1 : is_odd(n - 1); }
static int is_odd(unsigned n) { return n == 0 ? 0 : is_even(n - 1); }
static void hanoi(int n, char from, char to, char via, int *moves) {
  if (n == 0) return;
  hanoi(n - 1, from, via, to, moves);
  (*moves)++;
  if (n == 3) printf("%c->%c\n", from, to);
  hanoi(n - 1, via, to, from, moves);
}
int main(void) {
  int moves = 0;
  printf("%d %d\n", is_even(10), is_odd(7));
  hanoi(5, 'A', 'C', 'B', &moves);
  printf("%d\n", moves);
  return 0;
}
