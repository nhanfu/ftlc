float f(int c) {
  float a = 1.5f, b = -2.25f;
  float *p = c ? &a : &b;
  return *p;
}
int main(void) { return (int)f(1); }
