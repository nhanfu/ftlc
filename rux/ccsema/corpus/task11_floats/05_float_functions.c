float g(float a, double b) {
  float x = a * 2.0f;
  double y = b + (double)x;
  return (float)(y + 1.0);
}

double h(double a) {
  float b = g((float)a, a);
  return (double)b + a;
}

int main(void) {
  return (int)h(3.25);
}
