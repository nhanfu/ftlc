double f(double *p, float *q) {
  double a = p[1] + *(p + 2);
  float b = q[0] - q[1];
  *p = a;
  *q = b;
  p++;
  q++;
  return *p + (double)*q;
}

int main(void) {
  double x[4];
  float y[4];
  x[1] = 1.5;
  x[2] = 2.5;
  y[0] = 3.0f;
  y[1] = 1.0f;
  return (int)f(x, y);
}
