#include <string.h>
float h1(float x) {
    double d = (double)x;
    long b;
    memcpy(&b, &d, 8);
    b ^= (long)1 << 63;
    memcpy(&d, &b, 8);
    return (float)d;
}
double h2(double x) {
    long b;
    memcpy(&b, &x, 8);
    b &= 0x7fffffffffffffffL;
    memcpy(&x, &b, 8);
    return x;
}
int main(void) { return (int)h1(1.0f) + (int)h2(-2.0); }
