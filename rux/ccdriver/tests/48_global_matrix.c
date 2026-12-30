int printf(const char *fmt, ...);
double mat[3][3] = {
  { 1.0, 2.0, 3.0 },
  { 4.0, 5.0, 6.0 },
  { 7.0, 8.0, 9.0 }
};
double vec[3] = { 0.5, 1.5, 2.5 };
double out[3];
int main(void) {
  double *m = &mat[0][0];
  for (int i = 0; i < 3; i++) {
    double s = 0.0;
    for (int j = 0; j < 3; j++) s += m[i * 3 + j] * vec[j];
    out[i] = s;
  }
  printf("%.2f %.2f %.2f\n", out[0], out[1], out[2]);
  double total = out[0] + out[1] * 2.0 + out[2] * 3.0;
  printf("%.2f\n", total);
  return (int)(total * 2.0) & 127;
}
