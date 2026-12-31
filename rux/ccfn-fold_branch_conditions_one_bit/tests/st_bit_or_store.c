int buf[4];
int f(unsigned x, int *p) {
  *p = (int)x;
  if ((x - 0) <= 3 || (x - 4) <= 3) buf[1] = 7;
  return buf[1];
}
int main(void) { int v = 0; return f(5, &v) + v; }
