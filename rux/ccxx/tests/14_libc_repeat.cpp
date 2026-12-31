#include <stdio.h>
#include <string.h>
#include <stdlib.h>

class Str {
    char *p;
    int n;
public:
    Str(const char *s = "") : n((int)strlen(s)) { p = (char *)malloc(n + 1); strcpy(p, s); }
    Str(const Str &o) : n(o.n) { p = (char *)malloc(n + 1); strcpy(p, o.p); }
    ~Str() { free(p); }
    Str &operator=(const Str &o) {
        if (this != &o) { free(p); n = o.n; p = (char *)malloc(n + 1); strcpy(p, o.p); }
        return *this;
    }
    Str operator+(const Str &o) const {
        char *t = (char *)malloc(n + o.n + 1);
        strcpy(t, p);
        strcat(t, o.p);
        Str r(t);
        free(t);
        return r;
    }
    const char *c_str() const { return p; }
    int size() const { return n; }
    bool operator==(const Str &o) const { return strcmp(p, o.p) == 0; }
};

int main() {
    int x = -3;
    abs(x); abs(x); abs(x);
    Str a("ab"), b("cd"), c;
    c = a + b;
    c = c;
    c = c + c;
    printf("%s %d %d %d\n", c.c_str(), c.size(), c == a, abs(x) + abs(x) + abs(x));
    return 0;
}
