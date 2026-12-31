int f(int a) { int t[2]; t[0] = a; t[1] = a + 1; return t[0] + t[1]; }
int main(void) { return f(4); }
