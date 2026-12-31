int f(int a) { int x = a; int *p = &x; *p = 3; return x + *p; }
int main(void) { return f(4); }
