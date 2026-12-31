#include <math.h>
float f(double d) { float a = (float)d; return sinf(a) * cosf(a); }
float g(double d) { return sinf((float)d) * cosf((float)d); }
int main(void) { return (int)(f(0.5) + g(0.5)); }
