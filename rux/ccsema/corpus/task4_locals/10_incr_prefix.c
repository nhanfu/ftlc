int f(int a) { int x = a; int y = ++x; return x + y; }
int main(void) { return f(5); }
