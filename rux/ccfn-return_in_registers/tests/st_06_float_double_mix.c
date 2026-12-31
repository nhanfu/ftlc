struct D { double d; int i; };
struct D mkd(double x, int i) { struct D r; r.d = x; r.i = i; return r; }
int main(void) { struct D v = mkd(1.5, 2); return (int)v.d + v.i; }
