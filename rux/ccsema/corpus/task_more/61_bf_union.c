union U { int i; struct { unsigned lo : 8; unsigned hi : 8; } p; };
int main(void) { union U u; u.i = 0; u.p.lo = 0x34; u.p.hi = 0x12; return u.i; }
