int a[40], b[40], c[40];
void f(int *c, int *a, int *b) { for (long i = 0; i < 40; i++) c[i] = a[i] * b[i] - 1; }
int main(void){ f(c, a, b); return c[3]; }
