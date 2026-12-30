double f(double x) {
  return x * x * x - 3.0 * x * x + 2.5 * x - 1.25;
}
int main(void) { return (int)f(2.5) + (int)f(-0.5); }
