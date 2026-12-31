int f(void) { return "ab"[3]; }
int g(void) { return "ab"[2]; }
int h(void) { return *(int *)"ab"; }
int main(void) { return f() + g() + h(); }
