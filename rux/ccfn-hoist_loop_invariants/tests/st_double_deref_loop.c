int f(int n, int **pp) {
  int t = 0;
  for (int i = 0; i < n; i++) t += **pp + i;
  return t;
}
int main(void) { int a = 5; int *q = &a; return f(4, &q); }
