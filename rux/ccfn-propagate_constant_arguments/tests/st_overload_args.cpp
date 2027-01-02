/* calls of the two-argument overload must not be counted for the one-argument one */
__attribute__((noinline)) static int f(int a) { return a * 3; }
__attribute__((noinline)) static int f(int a, int b) { return a + b; }
int main(int argc, char **) { return f(argc) + f(7, argc) + f(7, argc + 1); }
