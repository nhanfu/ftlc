double f(double x) { return __builtin_fabs(x) + __builtin_sqrt(x) + __builtin_floor(x) + __builtin_ceil(x); }
float g(float x) { return __builtin_fabsf(x) + __builtin_sqrtf(x) + __builtin_floorf(x); }
int main(void) { return (int)f(2.25) + (int)g(3.5f); }
