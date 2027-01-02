int pick(const int *a, int n) {
  int best = 0;
  for (int i = 0; i < n; i++)
    best = a[i] > 3 ? 1 : 0;
  return best;
}
int main(void) { int a[3] = {5, 1, 7}; return pick(a, 3); }
