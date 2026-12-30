int main(void) { int a = -1; unsigned b = 2; long c = 5; unsigned long d = 7; return (a < b) + (c ? b : d) + (0 ? c : a); }
