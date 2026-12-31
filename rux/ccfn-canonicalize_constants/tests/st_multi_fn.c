int a(int x) { return x * 3 + 9; }
int b(int x) { return x * 3 + 9 + 9; }
int c(int x) { return a(x) + b(x) + 9; }
int main(void) { return c(2); }
