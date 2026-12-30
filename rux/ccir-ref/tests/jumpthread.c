int jumpthread(int a) {
    int r;
    if (a) r = 5;
    else r = 6;
    return r > 7;
}
int main(void) { return jumpthread(1); }
