import subprocess as sp,os,sys
T={
'vararg':('int vs(int,...);int main(void){printf("%d\\n",vs(2,1,2L));}','#include <stdarg.h>\nint vs(int n,...){va_list a;va_start(a,n);int r=va_arg(a,int);r+=va_arg(a,long)*10;va_end(a);return r;}'),
'vararg_dbl':('int vs(int,...);int main(void){printf("%d\\n",vs(2,1.5,2));}','#include <stdarg.h>\nint vs(int n,...){va_list a;va_start(a,n);int r=va_arg(a,double)*10;r+=va_arg(a,int);va_end(a);return r;}'),
'ret3':('struct T{char a[3];};struct T f(int);int main(void){struct T t=f(5);printf("%d\\n",t.a[2]);}','struct T{char a[3];};struct T f(int x){struct T t={{x,x,x+2}};return t;}'),
'ret8':('struct F{float a,b;};struct F f(float);int main(void){struct F t=f(5);printf("%g\\n",t.b);}','struct F{float a,b;};struct F f(float x){struct F t={x,x+1};return t;}'),
'ret16':('struct D{double x;int z;};struct D f(double);int main(void){struct D t=f(5);printf("%g %d\\n",t.x,t.z);}','struct D{double x;int z;};struct D f(double x){struct D t={x,7};return t;}'),
'arg_struct':('struct D{double x;int z;};struct T{char a[3];};int f(struct D,struct T,int);int main(void){struct D t={1.5,2};struct T u={{1,2,3}};printf("%d\\n",f(t,u,9));}','struct D{double x;int z;};struct T{char a[3];};int f(struct D d,struct T t,int k){return d.x*2+d.z*10+t.a[2]*100+k*1000;}'),
'gfp':('extern int(*g)(int);int main(void){printf("%d\\n",g(4));}','static int h(int x){return x*100;}int(*g)(int)=h;'),
'cb':('int cb(int(*)(int),int);int a(int x){return x+3;}int main(void){printf("%d\\n",cb(a,4));}','int cb(int(*f)(int),int x){return f(x);}'),
'cb_static':('int cb(int(*)(int),int);static int a(int x){return x+3;}int main(void){printf("%d\\n",cb(a,4));}','int cb(int(*f)(int),int x){return f(x);}static int a(int x){return x*9;}int zz(void){return cb(a,1);}'),
'getf':('int(*getf(int))(int);int main(void){printf("%d\\n",getf(1)(6));}','static int a(int x){return x+1;}static int b(int x){return x*2;}int(*getf(int k))(int){return k?b:a;}'),
'data':('extern int s;extern const int t[4];extern double d;int c;int back(void);int main(void){s+=5;c=9;d*=2;printf("%d %d %g %d\\n",s,t[2],d,back());}','int s=1;const int t[4]={1,2,3,4};double d=1.25;extern int c;int back(void){return c+s;}'),
'narrow':('unsigned char uc(int);short sh(int);_Bool bo(int);int f(unsigned char,short);int main(void){printf("%d %d %d %d\\n",uc(300),sh(70000),bo(256),f(300,70000));}','unsigned char uc(int x){return x;}short sh(int x){return x;}_Bool bo(int x){return x;}int f(unsigned char a,short b){return a+b;}'),
'statics':('static int h(int x){return x+1;}static int v=3;int k(void);int main(void){printf("%d %d %d\\n",h(1),v,k());}','static int h(int x){return x*50;}static int v=4;int k(void){return h(v);}'),
}
env=dict(os.environ)
def r(c):
    p=sp.run(c,stdout=sp.PIPE,stderr=sp.PIPE,env=env); return p.returncode,p.stdout,p.stderr[:80]
D,R=sys.argv[1:3]
for n,(a,b) in T.items():
    d='/home/claude/e2e/mf/'+n; os.makedirs(d,exist_ok=True)
    open(d+'/a.c','w').write('#include <stdio.h>\n'+a+'\n'); open(d+'/b.c','w').write(b+'\n')
    r([R,'-w','-O1',d+'/a.c',d+'/b.c','-o','/tmp/mr']); w=r(['/tmp/mr'])
    for o in ('-O0','-O1'):
        x=r(['sh',D,o,d+'/a.c',d+'/b.c','-o','/tmp/mx']); g=r(['/tmp/mx']) if x[0]==0 else x
        print(n,o,'ok' if g[:2]==w[:2] else ('WRONG',g,w[:2]))
