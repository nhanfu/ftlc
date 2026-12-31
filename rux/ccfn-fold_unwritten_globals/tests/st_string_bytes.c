int f(void) { return "ab"[2] + "ab"[1]; }
int g(void) { return *(int *)"abc"; }
int main(void) { return f() + g(); }
