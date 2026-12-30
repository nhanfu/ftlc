int g(int x) { return x + 1; }
int h(int x) { return x + 2; }
int main(void) { int (*fps[2])(int); fps[0] = g; fps[1] = h; return fps[0](1) + fps[1](2); }
