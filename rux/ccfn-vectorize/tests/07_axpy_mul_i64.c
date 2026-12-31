long a[1000], b[1000];
void f(long *a, long *b) { for (long i = 0; i < 1000; i++) a[i] = a[i] + b[i]; }
int main(void){ f(a, b); return a[3]; }
