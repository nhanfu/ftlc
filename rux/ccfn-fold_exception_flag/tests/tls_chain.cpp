// accesses to a lazy thread_local in a row with calls between them (the guard is loaded again after each call)
int init_val();
thread_local int tw = init_val();
int ext(int x);
int chain(int a, int b) {
    int s = tw;
    if (a > b) { s += ext(a); s += tw; }
    s += tw;
    if (s > 3) s = tw - s;
    return s + tw;
}
int main() { return chain(1, 2) + chain(4, 1); }
