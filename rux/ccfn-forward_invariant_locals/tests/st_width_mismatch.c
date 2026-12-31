int f(int a) { short s = (short)a; return s + (int)s; }
int g(int a) { unsigned char u = (unsigned char)a; int v = u; return v; }
int h(int a) { int t = a; return *(short *)&t; }
int main(void) { return f(4) + g(300) + h(5); }
