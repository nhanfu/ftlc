union U { int i; unsigned u; };
int main(void) { union U a, b; a.i = 42; b = a; return b.i; }
