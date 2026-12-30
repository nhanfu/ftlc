#define G(fmt, ...) f(fmt, ## __VA_ARGS__)
G(a) G(a,) G(a,b) G(a, b, c)
#define H(fmt, args...) g(fmt, ## args)
H(a) H(a,1)
