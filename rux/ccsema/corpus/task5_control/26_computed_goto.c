int main(void) {
  int x = 1;
  static void *t[2] = { &&a, &&b };
  goto *t[0];
a: x = 2;
b: x = 3;
  return x;
}
