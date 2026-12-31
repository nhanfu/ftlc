int a[1000], b[1000], c[1000];
void f(int *c, int *a, int *b) { for (long i = 0; i < 1000; i++) c[i] = a[i] + b[i]; }
int main(void){ f(c, a, b); return c[3]; }
