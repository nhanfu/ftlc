#include <string.h>
float neg_abs(float x) {
    double d = (double)x;
    unsigned long long bits;
    memcpy(&bits, &d, 8);
    bits = bits | 0x8000000000000000ULL;
    memcpy(&d, &bits, 8);
    return (float)d;
}
int main(void) { return (int)neg_abs(2.0f); }
