volatile double z;
volatile float zf;
double f(void) {
  double a = z;
  return a * 0.3333333333333333 + 1e300 - 1e-300 + 1.7976931348623157e308
       + 4.9406564584124654e-324 + 0.0 - 0.0 + 2.5e-10;
}
float g(void) {
  float a = zf;
  return a * 3.14159265f + 1.5f - 0.25f;
}
int main(void) { return (int)f() + (int)g(); }
