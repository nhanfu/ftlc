int f(int a) { if (a) goto skip; a = 10; skip: return a; }
int main(void) { return f(0); }
