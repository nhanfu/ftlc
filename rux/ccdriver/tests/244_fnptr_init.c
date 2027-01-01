// a function converted to void* or long in a static initializer is its address
#include <stdio.h>
static int add(int a,int b){return a+b;}
static void*vt[]={(void*)add,(void*)add,0};
static struct{void*p;long n;}st={add,(long)add};
static void*sp=(void*)add;static long sl=(long)add;
int main(){void*a=(void*)add;printf("%d %d %d %d %d %d\n",vt[0]==a,vt[1]==a,st.p==a,st.n==(long)a,sp==a,sl==(long)a);return 0;}
