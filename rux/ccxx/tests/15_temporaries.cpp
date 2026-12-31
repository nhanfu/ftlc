#include <stdio.h>
struct S { int n; S(int v):n(v){ printf("+%d ", n); } ~S(){ printf("~%d ", n); } };
struct P { int n; P(int v):n(v){ printf("P%d ", n); } };
void g(const S &s){ printf("g%d ", s.n); }
void gp(const P &p){ printf("gp%d ", p.n); }
int h(const P &p){ return p.n; }
int k = 0;
int main(){
    g(S(3)); printf("| ");
    printf("v%d ", S(4).n); printf("| ");
    int x = 0;
    if (x) g(S(5)); else g(S(6)); printf("| ");
    for (int i = 0; i < 2; i++) g(S(i + 10)); printf("| ");
    while (h(P(k++)) < 2) {} printf("| ");
    if (x && h(P(7)) > 0) printf("no "); if (x || h(P(8)) > 0) printf("yes "); printf("| ");
    int y = x ? h(P(20)) : h(P(21)); printf("%d | ", y);
    do k--; while (h(P(k)) > 0); printf("| ");
    for (int i = 0; h(P(i)) < 2; i = h(P(i + 1))) gp(P(100 + i)); printf("| ");
    int m = S(30).n; printf("m%d | ", m);
    for (S s(40); x < 1; x++) printf("in%d ", s.n);
    printf("| end\n");
    return 0;
}
