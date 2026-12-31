struct D { double x; long n; };
struct D mkd(double x, long n) { struct D d; d.x = x; d.n = n; return d; }
double total(struct D d) { return d.x + (double)d.n; }
int main(void) { struct D d = mkd(2.5, 4); return (int)total(d); }
