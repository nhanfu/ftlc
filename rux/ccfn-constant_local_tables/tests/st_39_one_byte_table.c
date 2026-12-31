int f(int i) {
  const unsigned char c[1] = {5};
  return c[i & 0];
}
int main(void) { return f(3); }
