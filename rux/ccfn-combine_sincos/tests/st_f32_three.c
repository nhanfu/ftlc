#include <math.h>
float f(float x) { return sinf(x) + cosf(x) + sinf(x * 2.0f) + cosf(x * 2.0f); }
int main(void) { return (int)f(0.5f); }
