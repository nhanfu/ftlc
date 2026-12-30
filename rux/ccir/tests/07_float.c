double dfun(double a, double b) { return a * b + a / b - b; }
float ffun(float a, float b) { return (a + b) * (a - b) / 3.0f; }
int cmp(double a, double b) {
  return (a < b) + 2*(a <= b) + 4*(a > b) + 8*(a >= b) + 16*(a == b) + 32*(a != b);
}
int main(void) { return (int)dfun(1.5, 2.25) + (int)ffun(1.0f, 0.5f) + cmp(1.0, 2.0); }
