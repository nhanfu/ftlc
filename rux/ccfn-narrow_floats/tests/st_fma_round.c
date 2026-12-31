#include <math.h>
float r1(float a, float b, float c) { return a * b + c; }
float r2(float a, float b) { return a / b - 1.0f; }
float r3(float a) { return (float)sqrt((double)a); }
int main(void) { return (int)r1(1.0f, 2.0f, 3.0f) + (int)r2(1.0f, 3.0f) + (int)r3(4.0f); }
