union U { int i; char c; };
union U f(union U u) { u.i += 1; return u; }
int main(void) { union U x; x.i = 5; return f(x).i; }
