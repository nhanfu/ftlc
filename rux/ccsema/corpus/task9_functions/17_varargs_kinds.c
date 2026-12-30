int f(int a, ...);
int main(void) { int x = 5; long l = 6; float fl = 1.5f; return f(1, x, l, fl, (char)4); }
