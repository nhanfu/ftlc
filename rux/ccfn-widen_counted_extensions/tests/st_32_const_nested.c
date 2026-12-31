long m[8][8];
long g(void) {
    long s = 0;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            s += m[i][j];
    return s;
}
int main(void) { return (int)g(); }
