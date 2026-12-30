int g[8];
int h(int i) {
  int t = g[i & 7];
  int u = g[(i + 1) & 7] * 3;
  return i + 1;
}
int main(void) { g[2] = 5; return h(2); }
