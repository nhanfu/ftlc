int add(int a, int b) { return a + b; }
int (*pick(int k))(int, int) { return add; }
int main(void) { int (*fp)(int, int) = pick(0); return fp(2, 3); }
