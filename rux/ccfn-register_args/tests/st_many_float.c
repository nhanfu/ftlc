struct F2 { float a; float b; };
float k(float a, float b, float c, float d, float e, float f, float g, float h, float i, struct F2 v) { return a + b + c + d + e + f + g + h + i + v.a + v.b; }
int main(void) { struct F2 v; v.a = 1.0f; v.b = 2.0f; return (int)k(1, 2, 3, 4, 5, 6, 7, 8, 9, v); }
