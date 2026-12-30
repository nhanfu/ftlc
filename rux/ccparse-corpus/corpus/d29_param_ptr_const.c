int f(const char *s, int *const p) { return *p + s[0]; }
int main(void) { return f(0, 0); }
