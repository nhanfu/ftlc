int main(void) { int x = 2, s = 0; switch (x) { case 1: s = 1; break; case 2: goto out; default: s = 9; } s = 7; out: return s; }
