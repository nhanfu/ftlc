#define F(x) G x
#define G(x) H(x)
#define H(x) x
F((1))
#define str(x) #x
#define xstr(x) str(x)
xstr(__LINE__) str(__LINE__)
