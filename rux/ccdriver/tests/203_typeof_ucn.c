#include <stdio.h>
#include <string.h>
#define SWAP(a,b) do { __typeof__(a) t_ = (a); (a) = (b); (b) = t_; } while (0)
#define MAX(a,b) ((__typeof__(a))((a) > (b) ? (a) : (b)))
struct P { int x, y; };
static int g[4] = {1,2,3,4};
__typeof__(g) h = {9,8,7,6};
typeof(struct P) mk(typeof(int) a) { typeof(struct P) p = {a, a+1}; return p; }
typedef __typeof__(sizeof(int)) sz;
int main(void){
  int a=3,b=5; SWAP(a,b);
  double x=1.5,y=2.5; SWAP(x,y);
  struct P p=mk(1), q=mk(10); SWAP(p,q);
  typeof(&p) pp=&p; typeof(*pp) c=*pp; typeof(p.x + 1L) l = 40;
  typeof(int[3]) ar = {1,2,3}; typeof(const char *) s = "h\u00e9 \u4e2d \U0001F600";
  printf("%d %d %g %g %d %d %d %zu %d %zu %zu\n",a,b,x,y,p.x,q.x,c.y,sizeof l,ar[2],sizeof ar,sizeof(typeof(g)));
  printf("%d %d %d %zu %s %zu %d\n", MAX(a,b), h[0], (int)sizeof(sz), sizeof(typeof(x)), s, strlen(s), (int)sizeof("\u00e9\u4e2d"));
  return 0;
}
