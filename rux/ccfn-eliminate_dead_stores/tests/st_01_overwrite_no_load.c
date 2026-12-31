int s1(int a) {
    int x[1];
    x[0] = a;
    x[0] = a * 5;
    x[0] = a + 9;
    return a;
}
int main(void) { return s1(2); }
