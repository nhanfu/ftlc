int main(void) { int s = 0; goto skip; int x = 5; s = x; skip: s += 2; goto out; s += 9; out: return s; }
