int a[4] = {1, 2, 3, 4};
int f(void) { int *p = a; p[1] = 9; return a[1] + a[2]; }
int main(void) { return f(); }
