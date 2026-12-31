struct Big { long a; long b; long c; };
struct Big mkbig(long x) { struct Big r; r.a = x; r.b = x + 1; r.c = x + 2; return r; }
long usebig(long x) { struct Big v = mkbig(x); return v.a + v.b + v.c; }
int main(void) { return (int)usebig(4); }
