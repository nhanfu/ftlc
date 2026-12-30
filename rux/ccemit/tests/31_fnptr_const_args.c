static double id(double x) { return x + 1.0; }
static float idf(float x) { return x * 2.0f; }
static long idl(long x) { return x + 10000000000L; }
static int idc(int x) { return x + 5; }
int main(void) {
  double (*fd)(double) = id;
  float (*ff)(float) = idf;
  long (*fl)(long) = idl;
  int (*fc)(int) = idc;
  double a = fd(2);
  float b = ff(1.5f);
  float c = ff(3);
  long d = fl(5);
  int e = fc(7);
  return ((int)a + (int)b + (int)c + (int)d + e) & 127;
}
