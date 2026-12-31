int f(int a) { int x = (signed char)a; return (unsigned char)x + x; }
int main(void) { return f(-3); }
