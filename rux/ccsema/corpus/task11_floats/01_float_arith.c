double f(double a, float b) {
  double x = a + b;
  float y = b * 2.0f;
  return x - (double)y;
}

int main(void) {
  return (int)f(1.5, 2.5f);
}
