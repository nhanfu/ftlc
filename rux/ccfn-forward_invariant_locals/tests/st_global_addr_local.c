static int gl = 9;
int f(int a) { int *p = &gl; *p = a; return *p + *p; }
int main(void) { return f(4); }
