struct F3 { float a; float b; float c; };
float k(struct F3 v, float w) { return v.a + v.b + v.c + w; }
int main(void) { struct F3 v; v.a = 1.0f; v.b = 2.0f; v.c = 3.0f; return (int)k(v, 0.5f); }
