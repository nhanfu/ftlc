int add(int a, int b) { return a + b; }
int apply(int (*fn)(int, int), int x) { return fn(x, 1); }
int main(void) { return apply(add, 4); }
