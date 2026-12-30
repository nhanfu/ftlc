int printf(const char *fmt, ...);
long mixw(int a, char b, short c, long d, unsigned e, int f, short g, char h, long i, int j, long k, int l) {
  long s = (long)a + (long)b + (long)c + d + (long)e + (long)f + (long)g + (long)h + i + (long)j + k + (long)l;
  return s;
}
double mix16(int a, double b, int c, double d, int e, double f, int g, double h,
             int i, double j, int k, double l, int m, double n, int o, double p) {
  return (double)a + b + (double)c + d + (double)e + f + (double)g + h
    + (double)i + j + (double)k + l + (double)m + n + (double)o + p;
}
double fl12(double a, double b, double c, double d, double e, double f,
            double g, double h, double i, double j, double k, double l) {
  return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h + 9*i + 10*j + 11*k + 12*l;
}
long int16(long a, long b, long c, long d, long e, long f, long g, long h,
           long i, long j, long k, long l, long m, long n, long o, long p) {
  return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h + 9*i + 10*j + 11*k + 12*l + 13*m + 14*n + 15*o + 16*p;
}
float f32many(float a, float b, float c, float d, float e, float f, float g, float h,
              float i, float j, float k) {
  return a + b*2 + c*3 + d*4 + e*5 + f*6 + g*7 + h*8 + i*9 + j*10 + k*11;
}
int main(void) {
  long w = mixw(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12);
  double z = mix16(1,1.5,2,2.5,3,3.5,4,4.5,5,5.5,6,6.5,7,7.5,8,8.5);
  double fl = fl12(1,2,3,4,5,6,7,8,9,10,11,12);
  long q = int16(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16);
  float f3 = f32many(1,2,3,4,5,6,7,8,9,10,11);
  printf("%ld %.1f %.1f %ld %.1f\n", w, z, fl, q, (double)f3);
  return (int)(w + (long)z + (long)fl + q + (long)f3) & 127;
}
