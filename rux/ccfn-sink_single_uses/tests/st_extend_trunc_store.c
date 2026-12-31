char c8[8];
short s16[8];
int f(int x) {
  char v = (char)(x + 1);
  short w = (short)(x * 3);
  c8[1] = v;
  s16[2] = w;
  return c8[1] + s16[2];
}
int main(void) { return f(5); }
