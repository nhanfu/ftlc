struct F2 { float a; float b; };
struct F2 mkf(float x) { struct F2 r; r.a = x; r.b = x * 2.0f; return r; }
int main(void) { struct F2 v = mkf(1.0f); return (int)(v.a + v.b); }
