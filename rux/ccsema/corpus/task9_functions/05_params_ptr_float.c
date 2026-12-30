double mix(float a, double b, const int *p, volatile int *q) { return a + b + *p + *q; }
int main(void) { int x = 2; int y = 3; return (int)mix(1.5f, 2.5, &x, &y); }
