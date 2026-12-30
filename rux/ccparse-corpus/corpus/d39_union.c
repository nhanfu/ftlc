union U { int i; char c; };
union U u;
int main(void) { u.i = 1; return u.i; }
