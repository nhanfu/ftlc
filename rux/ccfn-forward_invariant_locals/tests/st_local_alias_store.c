int f(int a) { int x = a; int *slot = &x; int v = *slot; return v + a; }
int main(void) { return f(4); }
