int deref(int *p) {
    return *p + p[1];
}

int main(void) {
    int v[2];
    int *q;
    int *const cp = v;
    const char *s = "hi";
    v[0] = 1;
    v[1] = 2;
    q = &v[0];
    q = q + 1;
    return deref(cp) + *q + s[0];
}
