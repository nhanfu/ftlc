struct PI { float a; float b; long c; };
float k(struct PI x) { return x.a * x.b + (float)x.c; }
int main(void) { struct PI x; x.a = 2.0f; x.b = 3.0f; x.c = 4; return (int)k(x); }
