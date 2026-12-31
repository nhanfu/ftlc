volatile double d;
volatile float f;
int main(void) { double *p = (double *)&d; float *q = (float *)&f; d = 1; d = 1e19; f = 2.5; return (int)(*p / 1e18) + (*p > 1e18) + (int)(*q * 2); }
