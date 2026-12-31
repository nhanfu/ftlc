int f(int n) {
    int s = 0;
    int i = 0;
    do {
        if (i == 2) {
            if (i > 1) s += 3;
            else s += 4;
        }
        s += i;
        i++;
    } while (i < n);
    return s;
}
int main(void) { return f(5); }
