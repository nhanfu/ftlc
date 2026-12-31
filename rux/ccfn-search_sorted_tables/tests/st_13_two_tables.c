static const int a[8] = {1, 3, 5, 7, 9, 11, 13, 15};
static const int b[8] = {2, 4, 6, 8, 10, 12, 14, 16};
int fa(int x) { int i; for (i = 0; i < 8; i++) if (a[i] == x) return i; return -1; }
int fb(int x) { int i; for (i = 0; i < 8; i++) if (b[i] == x) return i; return -1; }
int main(void) { return fa(9) + fb(12); }
