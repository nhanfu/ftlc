int f(void) { return 5; }
long g(void) { return 7L; }
int main(void) { return f() + (int)g(); }
