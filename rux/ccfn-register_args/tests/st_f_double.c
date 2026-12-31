struct DF { double d; float f; };
double k(struct DF x) { return x.d + x.f; }
int main(void) { struct DF x; x.d = 2.0; x.f = 1.5f; return (int)k(x); }
