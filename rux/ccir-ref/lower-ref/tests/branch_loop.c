int main(void) {
    int s = 0;
    for (int i = 0; i < 10; i++) {
        if (i & 1)
            s += i;
        else
            s -= 1;
    }
    return s;
}
