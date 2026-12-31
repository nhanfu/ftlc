int g[8];
int *gp;
int h(int i) {
  int *p = &g[i & 7];
  int v = *p;
  int w = v * 3 + 1;
  int z = w ^ v;
  gp = p;
  return i;
}
int main(void) { g[3] = 9; return h(3); }
