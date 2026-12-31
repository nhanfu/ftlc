int f(void) { return (signed char)"\xf0"[0] + (int)"\x80"[0]; }
int main(void) { return f(); }
