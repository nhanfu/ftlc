int a[4] = {1, 2, 3, 4};
int *p = &a[2];
int f(void) { return p[0] + *(p + 1); }
int main(void) { return f(); }
