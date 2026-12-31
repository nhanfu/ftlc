int a[1001], b[1001], c[1001];
void f(int *c, int *a, int *b) { for (long i = 0; i < 1001; i++) c[i] = a[i] + b[i]; }
int main(void){ f(c, a, b); return c[3]; }
