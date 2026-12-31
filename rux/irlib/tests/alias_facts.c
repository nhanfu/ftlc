/* alias facts of irlib.alias: classes of allocas, parameters and globals, constant offsets, strides, escapes */
int g[16];
int h;
int sink(int *p);
int keep(int *restrict p) { return p[1] + p[2]; }
int arr(int *q) {
  int a[8];
  a[2] = 3;
  a[5] = q[0];
  return a[2] + a[5] + g[3];
}
int strided(int n) {
  int b[16];
  int s = 0;
  for (int i = 0; i < n; i++) {
    b[i] = i;
    s += b[i];
  }
  return s;
}
int escapes(void) {
  int c[4];
  c[1] = 7;
  h = sink(c);
  return c[1] + h;
}
int phiok(int k) {
  int d[4];
  int *p = d;
  if (k) p = d + 1;
  *p = 5;
  return d[0];
}
static int hid[4];
int hidden(void) {
  hid[1] = 2;
  return hid[1] + hid[2];
}
int main(void) {
  return arr(g) + strided(3) + escapes() + phiok(1) + keep(g) + hidden();
}
