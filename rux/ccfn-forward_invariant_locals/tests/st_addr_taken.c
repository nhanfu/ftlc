int f(int a) { int x = a; int *p = &x; return *p + x; }
int main(void) { return f(4); }
