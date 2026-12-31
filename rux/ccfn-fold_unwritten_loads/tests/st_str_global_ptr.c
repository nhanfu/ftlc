const char *p = "xyz";
int f(void) { return p[1] + "xyz"[2]; }
int main(void) { return f(); }
