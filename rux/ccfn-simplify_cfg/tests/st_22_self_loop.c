int f(int x) {
  if (x) for (;;) { }
  return x;
}
int main(void) { return f(0); }
