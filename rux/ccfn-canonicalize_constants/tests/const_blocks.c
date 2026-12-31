int f(int x) {
    int a = 0;
    if (x > 3)
        a = x * 7 + 12;
    else
        a = x - 12;
    return a + 12;
}
int main(void) { return f(5); }
