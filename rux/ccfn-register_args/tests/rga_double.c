struct D { double x; long n; };
double total(struct D d) { return d.x + (double)d.n; }
int main(void) { struct D d; d.x = 2.5; d.n = 4; return (int)total(d); }
