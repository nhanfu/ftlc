int add(int a, int b) {
    int s = a + b;
    s = s * 2 - 1;
    return s;
}

int main(void) {
    int x = 3;
    int y;
    y = add(x, 4) % 5;
    return y;
}
