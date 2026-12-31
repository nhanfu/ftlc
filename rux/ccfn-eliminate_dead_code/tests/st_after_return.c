int ar(int a) {
  if (a > 3) {
    return a + 1;
    int dead = a * a;
    return dead - 4;
  }
  return a;
}
int main(void) { return ar(9); }
