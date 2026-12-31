static void g(int *p) { *p = 7; }
int f(int a) {
  int x = a;
  g(&x);
  return x;
}
int main(void) { return f(1); }
