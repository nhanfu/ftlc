#include <stdio.h>
struct Error { int code; const char *msg; Error(int c, const char *m) : code(c), msg(m) {} virtual const char *what() const { return msg; } };
struct IoError : Error { IoError() : Error(5, "io") {} const char *what() const override { return "io-error"; } };
struct Guard { int id; Guard(int i) : id(i) { printf("+%d ", id); } ~Guard() { printf("-%d ", id); } };
int inner(int x) { if (x & 1) throw x; return x; }
int middle(int x) {
    try { return inner(x) + inner(x + 2); }
    catch (int e) { if (e > 3) throw e + 1; return -e; }
}
int outer(int x) {
    int r = 0;
    try { r = middle(x); } catch (int e) { r = e * 3; }
    try { r += middle(x + 1); } catch (int e) { r -= e; }
    return r;
}
void deep(int n) {
    Guard g(n);
    if (n == 0) throw Error(1, "bottom");
    deep(n - 1);
    printf("not reached ");
}
void io() { Guard g(9); throw IoError(); }
void again() {
    try { throw "text"; }
    catch (const char *s) { printf("[%s] ", s); throw; }
}
struct Account {
    int balance = 100;
    void take(int n) { if (n > balance) throw Error(2, "funds"); balance -= n; }
};
int main() {
    printf("%d %d\n", outer(2), outer(5));
    try { deep(2); } catch (const Error &e) { printf("caught %d %s\n", e.code, e.what()); }
    try { io(); } catch (const Error &e) { printf("caught %s\n", e.what()); }
    try { again(); } catch (const char *s) { printf("again %s\n", s); }
    Account a;
    try { a.take(30); a.take(100); printf("no"); } catch (Error &e) { printf("%s %d\n", e.what(), a.balance); }
    try {
        for (int i = 0; i < 5; i++) {
            Guard g(i);
            if (i == 2) throw 2.5;
        }
    } catch (int) { printf("int"); } catch (double d) { printf("double %.1f\n", d); }
    try { try { throw 7; } catch (double) { printf("wrong"); } } catch (...) { printf("any\n"); }
    return 0;
}
