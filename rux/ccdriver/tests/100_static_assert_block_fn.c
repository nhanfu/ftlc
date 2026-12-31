_Static_assert(sizeof(int) == 4, "int");
static_assert(sizeof(long) == 8, "long");
int twice(int x) { return x * 2; }
int main(void) {
  _Static_assert(sizeof(short) == 2, "short");
  static_assert(sizeof(char) == 1, "char");
  int twice(int);
  extern int abs(int);
  int x = twice(5);
  return x + abs(-3) * 0;
}
