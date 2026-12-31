void f(int *a) { for (long i = 0; i < 1000; i++) a[i] = 7; }
int main(void){ int a[1000]; f(a); return a[3]; }
