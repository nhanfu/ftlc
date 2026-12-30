union U { int i; char c[4]; };
int main(void) { union U a[2]; a[0].i = 0x01020304; a[1].c[0] = 9; return a[0].c[1] + a[1].c[0]; }
