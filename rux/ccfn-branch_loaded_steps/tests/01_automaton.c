int f(const unsigned char *p, int n) {
  int state = 0;
  for (int i = 0; i < n; i++)
    state = p[state * 2 + i] > 5 ? 1 : 2;
  return state;
}
int main(void) { unsigned char a[64] = {0}; return f(a, 10); }
