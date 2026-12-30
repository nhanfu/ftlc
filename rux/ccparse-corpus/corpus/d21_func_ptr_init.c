int g(int x) { return x; }
int (*fp)(int) = g;
int main(void) { return fp(1); }
