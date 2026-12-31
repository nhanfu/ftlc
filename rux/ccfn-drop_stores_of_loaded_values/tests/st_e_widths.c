char cb[4];
short sb[4];
unsigned short ub[4];
float fb[4];
double db[4];
long *pb[4];
void f(char *c, short *s, unsigned short *u, float *fl, double *d, long **pp) {
    char a = *c;
    *c = a;
    short b = *s;
    *s = b;
    unsigned short e = *u;
    *u = e;
    float g = *fl;
    *fl = g;
    double h2 = *d;
    *d = h2;
    long *q = *pp;
    *pp = q;
}
int main(int argc, char **argv) {
    f(cb, sb, ub, fb, db, pb);
    return 0;
}
