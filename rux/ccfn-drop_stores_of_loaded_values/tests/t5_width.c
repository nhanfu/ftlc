int buf[4];
void f(int *p) {
    int x = *p;
    *p = x;
}
int main(int argc, char **argv) {
    f(buf);
    return buf[0];
}
