int g;
int f(int c, float *fp, int *ip) {
  if (c) *fp = 2.0f; else *fp = 3.0f;
  int v = *ip;
  return v + (int)*fp + g;
}
int main(void) { float x = 0.0f; int y = 0; return f(1, &x, &y); }
