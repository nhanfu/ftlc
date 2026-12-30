int apply(int (*fn)(int), int x) { return fn(x); }
int main(void) { return apply(0, 1); }
