int add(int a, int b) { return a + b; }
int (*pick(int k))(int, int) { return add; }
int main(void) { return pick(1)(2, 3); }
