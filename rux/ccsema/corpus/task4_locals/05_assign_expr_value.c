int f(int a) { int x; int y = (x = a + 1) * 2; return x + y; }
int main(void) { return f(2); }
