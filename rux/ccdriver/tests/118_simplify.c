int f(int a){int x=5; int y=x*3+1; int z = a+0; int w=a*1; int v=a*8; int u=a-a; unsigned q=(unsigned)a/16; return y+z+w+v+u+q+(a&a)+(a^0)+(y==16)+ (a<<0);}
int main(void){return f(3)&127;}
