int f(int a) {
  signed char c = a;
  unsigned char d = a + 1;
  short s = c;
  return c + d + s;
}
int main(void) { return f(300); }
