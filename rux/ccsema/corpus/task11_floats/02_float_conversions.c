double f(int i, unsigned u, long l, char c) {
  double a = i;
  double b = u;
  double d = l;
  double e = c;
  int x = (int)a;
  unsigned y = (unsigned)a;
  long z = (long)a;
  char w = (char)a;
  float g = (float)a;
  double h = (double)g;
  return a + b + d + e + x + y + z + w + h;
}

int main(void) {
  return (int)f(-3, 7u, 9, 2);
}
