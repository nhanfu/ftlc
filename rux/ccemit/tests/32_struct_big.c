struct Big { int a[4]; long b; double c; float d; };
struct Big make(int k) {
  struct Big x;
  for (int i = 0; i < 4; i++) x.a[i] = k + i;
  x.b = (long)k * 1000;
  x.c = (double)k * 0.5;
  x.d = (float)k * 1.25f;
  return x;
}
long consume(struct Big x, int k) {
  long s = x.b + (long)(x.c * 2.0) + (long)(x.d * 4.0);
  for (int i = 0; i < 4; i++) s += (long)x.a[i] * (i + k);
  return s;
}
int (*pf)(int) = 0;
int main(void) {
  struct Big x = make(3);
  struct Big y = make(7);
  long s = consume(x, 1) + consume(y, 2);
  struct Big arr[2];
  arr[0] = x;
  arr[1] = y;
  s += consume(arr[1], 3);
  return (int)(s & 127);
}
