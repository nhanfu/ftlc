int f(void) { return "a\0b"[2] + "a\0b"[1]; }
int g(void) { return ""[0]; }
int main(void) { return f() + g() + "\101\102"[1]; }
