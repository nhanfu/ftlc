int printf(const char *fmt, ...);
double gd[4] = { 1.25, -2.5, 3.75, 0.5 };
float gf[3] = { 0.25f, 4.5f, -1.25f };
struct Measurements { float lo; double mid; float hi; int count; };
struct Measurements gm = { -1.5f, 2.25, 8.5f, 3 };
int main(void) {
  struct Measurements *p = &gm;
  double sum = 0.0;
  float fsum = 0.0f;
  for (int i = 0; i < 4; i++) {
    gd[i] = gd[i] * (double)(i + 1);
    sum += gd[i];
  }
  for (int i = 0; i < 3; i++) {
    gf[i] += 1.0f;
    fsum += gf[i];
  }
  p->mid = sum / (double)p->count;
  p->hi = p->hi - p->lo;
  printf("%.2f %.2f %.2f %.2f %d\n", sum, (double)fsum, p->mid, (double)p->hi, p->count);
  return ((int)(sum * 4.0) + (int)(fsum * 2.0) + p->count) & 127;
}
