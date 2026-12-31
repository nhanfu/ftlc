struct F2 { float a; float b; };
struct F2 swap(struct F2 v) { struct F2 r; r.a = v.b; r.b = v.a; return r; }
float k(struct F2 v) { struct F2 r = swap(v); return r.a - r.b; }
int main(void) { struct F2 v; v.a = 1.0f; v.b = 4.0f; return (int)k(v); }
