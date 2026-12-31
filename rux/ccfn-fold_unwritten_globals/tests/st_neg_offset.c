static int a[4] = {1, 2, 3, 4};
int f(void) { int *p = &a[2]; return p[-1] + p[1]; }
int main(void) { return f(); }
