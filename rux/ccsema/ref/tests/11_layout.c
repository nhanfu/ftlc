struct inner {
    char c;
    short s;
};

struct mixed {
    char a;
    int b;
    char c;
    struct inner in;
    long d;
    char tail[3];
};

struct flex {
    int n;
    struct inner items[];
};

struct linked {
    int v;
    struct linked *next;
    char name[5];
};

struct arr_of {
    struct inner pair[3];
    char z;
};

struct anon_holder {
    struct {
        int a;
        char b;
    } inner_anon;
    unsigned short u;
};

struct mixed g_mixed;
struct flex *g_flex;
struct linked g_linked;
struct arr_of g_arr;
struct anon_holder g_holder;

int use(struct mixed *m, struct flex *f) {
    return m->a + f->n + g_linked.v;
}

int main(void) {
    return use(&g_mixed, g_flex);
}
