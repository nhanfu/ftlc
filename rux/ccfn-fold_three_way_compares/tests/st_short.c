int f(short a, short b) { return ((a > b) - (a < b)) == 0; }
int g(char a, char b) { return ((a > b) - (a < b)) != 0; }
int main(void) { return f(1, 2) + g(3, 4); }
