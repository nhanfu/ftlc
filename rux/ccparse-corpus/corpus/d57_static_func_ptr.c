static int g(int x) { return x; }
static int (*fp)(int) = g;
int main(void) { return fp(1); }
