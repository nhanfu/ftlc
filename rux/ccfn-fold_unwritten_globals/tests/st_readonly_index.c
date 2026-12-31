static const int tab[8] = {3, 1, 4, 1, 5, 9, 2, 6};
int f(int i) { return tab[i] + tab[7] - tab[0]; }
int main(void) { return f(3); }
