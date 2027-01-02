int walk(const unsigned char *p, int n, int *other) {
  int state = 0, hits = 0, sum = 0;
  for (int i = 0; i < n; i++) {
    int c = p[state + i] > 5;
    state = c ? 2 : 1;
    hits += c ? 10 : 3;
    sum += c ? hits : state;
  }
  *other = sum;
  return state * 100 + hits;
}
int main(void) { unsigned char a[64] = {9, 9, 9, 1, 9, 1}; int o; return (walk(a, 12, &o) + o) & 255; }
