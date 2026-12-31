struct F2 { float a; float b; };
struct D1 { double x; };
double g(int x, struct F2 v, double d, struct D1 e, long y) { return x + v.a * v.b + d + e.x + y; }
int main(void) { struct F2 v; struct D1 e; v.a = 1.5f; v.b = 2.0f; e.x = 0.25; return (int)g(3, v, 4.0, e, 7); }
