int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
int apply(int (*f)(int), int x) { return f(x); }
int main(void) {
  int (*p)(int) = inc;
  int (*q)(int) = dec;
  return apply(p, 10) + apply(q, 4) + (p == q);
}
