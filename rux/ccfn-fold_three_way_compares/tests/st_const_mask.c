int f(int a, int b) { return ((a > b) - (a < b)) > -2; }
int g(int a, int b) { return ((a > b) - (a < b)) > 1; }
int h(int a, int b) { return ((a > b) - (a < b)) == 1; }
int k(int a, int b) { return ((a > b) - (a < b)) != -1; }
int main(void) { return f(1, 2) + g(1, 2) + h(3, 2) + k(3, 4); }
