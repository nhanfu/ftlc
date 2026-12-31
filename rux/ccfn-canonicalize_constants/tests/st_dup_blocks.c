int f(int x) {
    int a = x + 5;
    if (x > 0)
        a = a + 5;
    else
        a = a * 5 + 5;
    return a + 5;
}
int main(void) { return f(3); }
