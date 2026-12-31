struct F2 { float a; float b; };
float sumf(struct F2 v) { return v.a + v.b; }
int main(void) { struct F2 v; v.a = 1.0f; v.b = 2.0f; return (int)sumf(v); }
