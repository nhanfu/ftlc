int b(int x);
int a(int x) { return b(x) + 1; }
int b(int x) { return x * 2; }
int main(void) { return a(3); }
