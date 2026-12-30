#define xy 42
#define AB 3
#define CAT(a,b) a##b
#define EXP(a,b) CAT(a,b)
CAT(x,y) CAT(A,B) EXP(A,B) EXP(x,y)
