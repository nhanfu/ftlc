#define CNT(...) CNT_(0, ##__VA_ARGS__, 5,4,3,2,1,0)
#define CNT_(z,a,b,c,d,e,f,...) f
#define LOG(fmt, ...) printf(fmt, ##__VA_ARGS__)
int a = CNT();
int b = CNT(x);
int c = CNT(x, y, z);
int d = LOG("plain");
int e = LOG("%d", 7);
