struct F2 { float a; float b; };
float k(struct F2 v) { return v.a - v.b; }
int main(void) { struct F2 s; struct F2 t; s.a = 5.0f; s.b = 1.0f; t = s; return (int)k(t) + (int)k(s); }
