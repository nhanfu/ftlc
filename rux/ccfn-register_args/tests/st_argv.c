struct P { long a; long b; };
long k(struct P p, int argc) { return p.a + p.b + argc; }
int main(int argc, char **argv) { struct P p; p.a = argc; p.b = argv[0][0]; return (int)k(p, argc); }
