int f(const int x, const volatile int y) { return x + y; }
int main(void) { return f(3, 4); }
