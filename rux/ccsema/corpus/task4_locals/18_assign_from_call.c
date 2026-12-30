int g(int x) { return x + 1; }
int f(int a) { int x; x = g(a); x = g(x); return x; }
int main(void) { return f(1); }
