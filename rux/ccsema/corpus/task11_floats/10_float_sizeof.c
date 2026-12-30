int f(double a, float b) {
  int s1 = sizeof(float);
  int s2 = sizeof(double);
  int s3 = sizeof a;
  int c = a > b ? 1 : 0;
  double x = c ? a : b;
  float y = (float)(c ? a : b);
  return s1 + s2 + s3 + (int)x + (int)y;
}

int main(void) {
  return f(2.5, 1.5f);
}
