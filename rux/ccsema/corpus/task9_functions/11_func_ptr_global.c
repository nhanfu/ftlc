int g(int x) { return x + 1; }
int (*fp)(int) = g;
int main(void) { return fp(4); }
