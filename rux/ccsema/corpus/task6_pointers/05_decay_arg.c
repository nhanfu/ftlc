int f(int *p) { return p[1]; }
int main(void) { int a[2]; a[0] = 1; a[1] = 2; return f(a); }
