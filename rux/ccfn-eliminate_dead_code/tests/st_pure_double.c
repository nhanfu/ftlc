__attribute__((const)) double ext_dc(double);
__attribute__((pure)) double ext_dp(double);
double pdl(double a) {
  double r = ext_dc(a);
  double s = ext_dp(r) + 1.0;
  return a * 2.0;
}
int main(void) { return (int)pdl(2.5); }
