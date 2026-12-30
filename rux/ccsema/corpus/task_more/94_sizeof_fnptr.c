int f(int x) { return x; }
int main(void) { int (*p)(int) = f; return sizeof(p) + sizeof(int (*)(int)) + (p != 0); }
