int a[100];
void f(int *a, long n) { for (long i = 0; i < n; i++) a[i] = a[i] * 3 + 1; }
int main(void){ f(a, 100); return a[3]; }
