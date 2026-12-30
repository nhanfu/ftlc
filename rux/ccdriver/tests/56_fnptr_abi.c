int printf(const char *fmt, ...);
double mix16(int a, double b, int c, double d, int e, double f, int g, double h,
             int i, double j, int k, double l, int m, double n, int o, double p) {
  return (double)a + b*2 + (double)c*3 + d*4 + (double)e*5 + f*6 + (double)g*7 + h*8
    + (double)i*9 + j*10 + (double)k*11 + l*12 + (double)m*13 + n*14 + (double)o*15 + p*16;
}
double mix16b(int a, double b, int c, double d, int e, double f, int g, double h,
              int i, double j, int k, double l, int m, double n, int o, double p) {
  return (double)a - b*2 + (double)c*3 - d*4 + (double)e*5 - f*6 + (double)g*7 - h*8
    + (double)i*9 - j*10 + (double)k*11 - l*12 + (double)m*13 - n*14 + (double)o*15 - p*16;
}
int main(void) {
  double (*p)(int,double,int,double,int,double,int,double,int,double,int,double,int,double,int,double) = mix16;
  double (*q)(int,double,int,double,int,double,int,double,int,double,int,double,int,double,int,double) = mix16b;
  double r = p(1,1.5,2,2.5,3,3.5,4,4.5,5,5.5,6,6.5,7,7.5,8,8.5);
  double s = q(1,1.5,2,2.5,3,3.5,4,4.5,5,5.5,6,6.5,7,7.5,8,8.5);
  printf("%.1f %.1f\n", r, s);
  return (int)(r + s) & 127;
}
