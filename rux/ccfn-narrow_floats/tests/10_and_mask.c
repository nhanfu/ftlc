#include <string.h>
float fabs2(float x, float y) {
    double d = (double)x * (double)y;
    unsigned long long bits;
    memcpy(&bits, &d, 8);
    bits = bits & 0x7fffffffffffffffULL;
    memcpy(&d, &bits, 8);
    return (float)(d + 0.5);
}
int main(void) { return (int)fabs2(-2.0f, 3.0f); }
