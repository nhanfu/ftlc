typedef int (*fn_t)(int);
int g(int x) { return x + 1; }
int main(void) { fn_t fp = g; return fp(1); }
