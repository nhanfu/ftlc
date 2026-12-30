static int add_pair(int a, int b, int c) { return a + b + c; }
static int add(int a, int b) { return a + b; }
int main(void) {
  int (*f)(int, int) = add;
  int x = add_pair(1, 2, 3);
  return f(1, 2) + x * 0;
}
