union U { int i; char c; };
int f(union U u) { return u.i; }
int main(void) { union U a = {65}; union U b = {.c = 7}; return f(a) + b.c; }
