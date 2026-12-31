int f(int a) { int r = 0; int ov = __builtin_add_overflow(a, 5, &r); return r + ov; }
int main(void) { return f(4); }
