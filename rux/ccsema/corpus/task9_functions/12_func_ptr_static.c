static int g(int x) { return x + 1; }
int main(void) { static int (*fp)(int) = g; return fp(4); }
