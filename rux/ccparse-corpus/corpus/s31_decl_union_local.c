int main(void) { union U { int i; char c; }; union U u; u.i = 1; return u.i; }
