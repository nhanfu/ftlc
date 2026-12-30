int f(void) { return 5; }
int main(void) { int x = 3; int y = sizeof(f() + x++); return y + x + (sizeof(int[1 + 2]) > 0); }
