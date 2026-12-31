#ifndef FNPTR_H
#define FNPTR_H
typedef int (*iop)(int, int);
int add(int, int);
int mul(int, int);
typedef double (*dop)(double, double);
struct Ops { iop io; dop dou; const char *name; };
extern struct Ops gops[2];
extern iop gcur;
void set_cur(int k);
iop pick_iop(int k);
iop make_adder(int k);
double apply_d(dop f, double a, double b);
double call_d(dop f, double a, double b);
int apply_i(iop f, int a, int b);
long vsum_i(int n, ...);
iop ret_local(int k);
iop ret_var(int k);
iop ret_param(iop f);
double (*pick_dop(int k))(double, double);
#endif
