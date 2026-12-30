static int a = 1;
int f(void) { static int b = 2; return a + b; }
int c = 3;
int main(void) { return f() + c; }
