#define X 1
#define ID(x) x
#define CAT(a,b) a##b
ID(CAT(X,2)) CAT(X,2) ID(X)
