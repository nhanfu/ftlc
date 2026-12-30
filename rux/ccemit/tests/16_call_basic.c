int add3(int a, int b, int c) { return a + b * 2 + c * 3; }
long mix(long x, int y) { return x * 5L + y; }
void bump(int *p, int v) { *p = *p + v; }
int main(void) {
  int z = 4;
  bump(&z, 9);
  return (int)(mix(add3(1, 2, 3), z) & 255);
}
