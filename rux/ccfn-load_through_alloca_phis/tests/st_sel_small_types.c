int f(int c) {
  signed char a = -5, b = 7;
  signed char *p = c ? &a : &b;
  return *p;
}
int main(void) { return f(0); }
