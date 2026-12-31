#include <stdio.h>
typedef struct{int k;int v;}E; static E tab[65536]; static char big[3000000]; int counts[1<<17]; static char small_init[300000]="abc";
int main(void){long s=0; for(long i=0;i<(long)sizeof big;i++) s+=big[i]; big[sizeof big-1]=5; tab[65535].v=7; counts[131071]=3; printf("%ld %d %d %d %s %zu\n",s,tab[65535].v,counts[131071],big[sizeof big-1],small_init,sizeof tab); return 0;}
