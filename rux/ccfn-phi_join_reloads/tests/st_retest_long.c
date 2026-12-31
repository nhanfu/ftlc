long gl;
long f(long *p, long e, long c) {
  long r = 0;
  if (*p == e) r = *p + c;
  if (*p == e) return r + 1;
  return r + 7;
}
int main(void) { return (int)f(&gl, 2, 3); }
