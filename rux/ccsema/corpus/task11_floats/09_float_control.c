double f(double a) {
  double x = 0.0;
  int i = 0;
  while (i < 3) {
    x = x + a;
    i++;
  }
  for (double d = 0.5; d < 2.0; d = d + 0.5) {
    x = x + d;
  }
  do {
    x = x - 0.25;
  } while (x > 10.0);
  return x;
}

int main(void) {
  return (int)f(1.0);
}
