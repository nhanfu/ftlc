#ifndef BIG_H
#define BIG_H
struct Big { long a[5]; double d[4]; char tag; };
struct Mixed { double d1; double d2; int i1; int i2; };
struct Small { float a, b; int c; };
struct Tiny { char a[3]; };
struct Big make_big(int x);
struct Mixed make_mixed(double x, int y);
struct Small make_small(int x);
long consume_big(struct Big b, struct Mixed m, int k, double z);
double consume_mixed(struct Mixed m, struct Small s, struct Tiny t, int a, int b, int c, int d, int e, int f);
#endif
