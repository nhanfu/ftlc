int f(int *p, int i) { return p[(long)(i + 1)]; }
int main(void) { int a[4] = {1, 2, 3, 4}; return f(a, 1); }
