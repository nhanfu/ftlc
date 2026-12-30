int f(int *a, int i) { a[i++] += 10; return a[0] * 100 + a[1] * 10 + i; }
int main(void) { int a[2] = {1, 2}; return f(a, 0); }
