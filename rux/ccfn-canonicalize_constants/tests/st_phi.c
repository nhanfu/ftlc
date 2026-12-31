int f(int x) {
    int a = x > 0 ? 5 : 6;
    int b = x < 9 ? 5 : 7;
    int c = x == 2 ? 5 : a;
    return a + b + c + 5;
}
int main(void) { return f(3); }
