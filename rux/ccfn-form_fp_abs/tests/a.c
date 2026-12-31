typedef unsigned long long u64;
typedef unsigned u32;
double ab(double x) { union { double d; u64 u; } v; v.d = x; v.u &= 0x7fffffffffffffffULL; return v.d; }
float abf(float x) { union { float d; u32 u; } v; v.d = x; v.u &= 0x7fffffffu; return v.d; }
double cs(double x, double y) { union { double d; u64 u; } a, b; a.d = x; b.d = y; a.u = (a.u & 0x7fffffffffffffffULL) | (b.u & 0x8000000000000000ULL); return a.d; }
float csf(float x, float y) { union { float d; u32 u; } a, b; a.d = x; b.d = y; a.u = (b.u & 0x80000000u) | (a.u & 0x7fffffffu); return a.d; }
double sg(double x) { union { double d; u64 u; } v; v.d = x; v.u &= 0x8000000000000000ULL; return v.d; }
double ab0(double x) { union { double d; u64 u; } v; v.d = x; v.u &= 0x7fffffffffffffffULL; return v.d + 0.0; }
int main(void) { return (int)(ab(-3.0) + abf(-2.0f) + cs(1.0, -1.0) + csf(5.0f, -1.0f) + sg(-1.0) + ab0(-4.0)); }
