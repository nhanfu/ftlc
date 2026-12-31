struct C { char c; float f; };
float k(struct C x) { return x.f + x.c; }
int main(void) { struct C x; x.c = 2; x.f = 1.5f; return (int)k(x); }
