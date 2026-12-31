double rc1(double x) { return (double)(float)x; }
double rc2(double x, double y) { return (double)(float)(x * y); }
float rc3(double x) { return (float)(x + 0.25); }
int main(void) { return (int)rc1(1.5) + (int)rc2(2.0, 3.0) + (int)rc3(4.0); }
