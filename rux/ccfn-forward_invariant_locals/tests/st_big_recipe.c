int f(int a, int b) {
  int x = ((a * 3 + b) ^ (a << 2)) + ((b * 5 - a) & (a | b)) + ((a + 7) * (b + 9)) - ((a ^ b) >> 1);
  return x * x + x;
}
int main(void) { return f(3, 4); }
