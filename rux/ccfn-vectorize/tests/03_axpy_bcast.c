int c[1000], b[1000];
void f(int *c, int *b, int s) { for (long j = 0; j < 1000; j++) c[j] += s * b[j]; }
int main(void){ f(c, b, 3); return c[3]; }
