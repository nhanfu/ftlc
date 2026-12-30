union U { int i; struct { short a; short b; }; };
union U u;
int main(void) { u.i = 1; return u.i; }
