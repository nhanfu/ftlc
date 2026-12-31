static const int tab[5] = {1, 2, 3, 4, 5};
int f(int n) { int s = 0; for (int i = 0; i < n; i++) s += tab[i]; return s + tab[4]; }
int main(void) { return f(5); }
