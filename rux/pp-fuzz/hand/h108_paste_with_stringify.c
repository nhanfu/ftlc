#define S(x) #x
#define C(a,b) a##b
C(S,)(q) S(C(a,b))
