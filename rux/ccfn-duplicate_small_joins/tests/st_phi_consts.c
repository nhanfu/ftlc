int sel(int c) {
    int x;
    if (c > 2) x = 10; else if (c > 0) x = 20; else x = 30;
    return x;
}
int main(void) { return sel(1); }
