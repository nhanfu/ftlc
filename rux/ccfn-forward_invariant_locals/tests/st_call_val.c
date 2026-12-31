int g(int v);
int f(int a) { int x = g(a); return x + x; }
int main(void) { return f(4); }
int g(int v) { return v + 1; }
