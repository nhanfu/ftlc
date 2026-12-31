volatile int sink;
int f(int a) { if (a % 1 == 0) sink = 1; return 0; }
int main(void) { return f(8); }
