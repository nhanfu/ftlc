#include <stdio.h>
static int k(int c){switch(c){case 0 ... 9: return 1; case 10: return 2; case 'A' ... 'Z': return 3; case -9 ... -3: return 4; default: return 0;}}
static const char *who(void){return __func__;}
int main(void){int s=0; for(int i=-12;i<100;i++) s=s*3+k(i); long long L=5; switch(L){case 1LL ... 100LL: s+=1; break;} printf("%d %s %s %d %s\n", s, who(), __func__, (int)sizeof(__func__), __FUNCTION__); return 0;}
