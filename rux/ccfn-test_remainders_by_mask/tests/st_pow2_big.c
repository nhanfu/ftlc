volatile int sink;
int f(int a) { if (a % 1073741824 != 0) sink = 1; return 0; }
int g(long a) { if (a % 4611686018427387904L == 0) sink = 2; return 0; }
int main(void) { return f(8) + g(8); }
