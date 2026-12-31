int f(void) { return "same"[1] + "same"[3] + "other"[0]; }
int g(void) { return *(int *)"same"; }
int main(void) { return f() + g(); }
