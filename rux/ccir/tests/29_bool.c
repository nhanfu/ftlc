_Bool b1, b2;
int f(int x) {
  _Bool a = x != 0;
  _Bool b = x > 5;
  b1 = a;
  b2 = b && a;
  return b1 + b2 + (a || b) + !a;
}
int main(void) { return f(7) + f(0) + (int)b2; }
