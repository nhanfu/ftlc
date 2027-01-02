int f(const int *a, int n) {
  int level = 100, under = 0, over = 0;
  for (int i = 0; i < n; i++) {
    int next = level - a[i] + 5;
    int low = next < 10;
    under += low;
    over += (next < 10);
    level = low ? 10 : next;
  }
  return level * 16 + under + over;
}
int main(void) { int a[6] = {50, 70, 1, 2, 90, 3}; return f(a, 6) % 251; }
