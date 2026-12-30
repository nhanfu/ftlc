int f(int x) { return x + 1; }
int main(void) { int (*p)(int) = f; return ((int (*)(int))p)(3); }
