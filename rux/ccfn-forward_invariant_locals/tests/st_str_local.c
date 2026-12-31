int f(int a) { const char *s = "abcd"; int b = a + 1; return s[1] + s[2] + b; }
int main(void) { return f(4); }
