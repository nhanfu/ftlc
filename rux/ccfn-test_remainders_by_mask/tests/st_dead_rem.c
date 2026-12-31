volatile int sink;
int f(int a) { int r = a % 8; sink = a; return 0; }
int main(void) { return f(8); }
