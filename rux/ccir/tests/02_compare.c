int scmp(int a, int b) {
  return (a < b) + 2*(a <= b) + 4*(a > b) + 8*(a >= b) + 16*(a == b) + 32*(a != b);
}
int ucmp(unsigned a, unsigned b) {
  return (a < b) + 2*(a <= b) + 4*(a > b) + 8*(a >= b) + 16*(a == b) + 32*(a != b);
}
int main(void) { return scmp(-1, 2) + ucmp(5u, 5u); }
