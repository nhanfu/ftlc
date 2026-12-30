int f(int n) { int i = 0; top: i++; if (i < n) goto top; return i; }
int main(void) { return f(4); }
