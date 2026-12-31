struct N { long a[2]; double d; };
double k(struct N n) { return n.a[0] + n.a[1] + n.d; }
int main(void) { struct N n; n.a[0] = 1; n.a[1] = 2; n.d = 0.5; return (int)k(n); }
