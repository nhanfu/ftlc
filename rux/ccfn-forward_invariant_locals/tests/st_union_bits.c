union U { float f; unsigned u; };
unsigned f(int a) { union U un; un.f = (float)a; unsigned k = un.u; return k + k; }
int main(void) { return (int)f(4) & 1; }
