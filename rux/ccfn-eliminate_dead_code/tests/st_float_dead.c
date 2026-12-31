double fd(double a, double b) {
  double x = a * b;
  double y = x + 2.5;
  double z = a / b;
  return a - 1.0;
}
int main(void) { return (int)fd(3.0, 4.0); }
