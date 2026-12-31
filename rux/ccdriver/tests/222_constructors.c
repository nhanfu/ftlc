#include <stdio.h>
#include <stdlib.h>
__attribute__((constructor)) static void init(void){puts("ctor");}
__attribute__((destructor)) static void fini(void){puts("dtor");}
__attribute__((section(".mysec"))) int insec = 3;
int maybe0;
__attribute__((always_inline)) static inline int ai(int x){return x+1;}
__attribute__((unused)) static int unused_v;
__attribute__((format(printf,1,2))) static void lg(const char*f,...){(void)f;}
__attribute__((pure)) int pp(int x){return x;}
__attribute__((visibility("hidden"))) int hid(void){return 2;}
int main(void){ printf("main %d %d %d\n", insec, maybe0-1, ai(1)+hid()+pp(1)); lg("x"); return 0;}
