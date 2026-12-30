struct Big { long a[8]; };
long f(long x) {
  struct Big b;
  for (int i = 0; i < 8; i++) b.a[i] = x + i;
  struct Big c = b;
  return c.a[3] + c.a[7];
}
int main(void) { return (int)f(11); }
