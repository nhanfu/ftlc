int main(void) { int a = 0, b = 5, c = 0; if (a ? b : c) return 1; if (!(a ? c : b)) return 2; return 3; }
