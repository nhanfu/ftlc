static int alpha(int x) { return x + 1; }
static int alpha_beta(int x) { return x + 2; }
static int alpha_beta_gamma(int x) { return x + 3; }
static int beta(int x) { return x * 2; }
static int gamma(int x) { return x * 3; }
static int delta(int x) { return x - 7; }
static int add_pair(int a, int b, int c) { return a + b + c; }
static int add(int a, int b) { return a + b; }
static int add_long(int a, int b, int c, int d, int e, int f, int g, int h, int i) {
  return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h + 9*i;
}
static int sub(int a, int b, int c, int d, int e, int f, int g, int h, int i) {
  return a - b + c - d + e - f + g - h + i;
}
double fda(int a, double b, int c, double d, int e, double f) {
  return a + b + c + d + e + f;
}
int main(void) {
  int (*fs[5])(int) = { alpha, alpha_beta, beta, gamma, delta };
  int s = 0;
  for (int i = 0; i < 5; i++) s += fs[i](10 + i);
  int (*h)(int) = alpha_beta_gamma;
  int (*f2)(int,int) = add;
  int (*f9)(int,int,int,int,int,int,int,int,int) = add_long;
  int (*s9)(int,int,int,int,int,int,int,int,int) = sub;
  double (*fd)(int,double,int,double,int,double) = fda;
  s += h(100) + add_pair(1,2,3) + f2(4,5) + f9(1,2,3,4,5,6,7,8,9) + s9(9,8,7,6,5,4,3,2,1);
  double d = fd(1, 2.5, 3, 4.5, 5, 6.5);
  s += (int)d;
  return s & 255;
}
